from __future__ import annotations
from typing import Any
from discopy import closed, symmetric, frobenius
from .representation import Scalar, Sequence, Mapping, Anchor, Alias, Document, Stream
from ..core import Language, Copy, Merge, Discard, Program, Data, Titi

# Create diagram instances for copy, merge, discard
copy = Copy(Language, 2) >> closed.Id(Language ** 2)
merge = Merge(Language, 2) >> closed.Id(Language)
discard = Discard(Language) >> closed.Id(closed.Ty())

# Ensure Language is the base closed.Ty
L = Language

def make_copy(n):
    if n <= 1: return closed.Id(Language ** n)
    return Copy(Language, n) >> closed.Id(Language ** n)

def make_merge(n):
    if n <= 1: return closed.Id(Language ** n)
    return Merge(Language, n) >> closed.Id(Language)

# Helper to extract static arguments
def extract_args(box):
    """Recursively extract static arguments from boxes, following representation kinds."""
    if hasattr(box, 'kind') and box.kind == "Scalar":
        val = getattr(box, 'value', None)
        return (str(val),) if val is not None else ()
    
    # If it's a diagram (composition or tensor), recurse its boxes
    if hasattr(box, 'boxes') and not hasattr(box, 'kind'):
        args = []
        for b in box.boxes:
            b_name = getattr(b, 'name', '')
            if b_name in ["Δ", "μ", "ε"]: continue
            args.extend(extract_args(b))
        return tuple(args)

    # If it's a YamlBox with children
    children = getattr(box, 'children', None)
    if children:
        args = []
        for item in children:
            args.extend(extract_args(item))
        return tuple(args)
    
    # If it's a YamlBox with nested content
    nested = getattr(box, 'nested', None)
    if nested:
        return extract_args(nested)

    return ()

def sequential_compose(items):
    import computer.yaml
    if not items: return closed.Id(Language)
    res = computer.yaml.construct_functor(items[0])
    for item in items[1:]:
        res = res >> computer.yaml.construct_functor(item)
    return res

def construct_box(box) -> closed.Diagram:
    import computer.yaml
    
    tag = getattr(box, 'tag', None)
    value = getattr(box, 'value', None)
    nested = getattr(box, 'nested', None)
    name = getattr(box, 'name', None)
    kind = getattr(box, 'kind', name)
    anchor_name = getattr(box, 'anchor_name', None)

    # 1. Handle Titi Special Case
    if kind == "Titi" or tag == "titi" or tag == "titi/script":
        # Initial inside is the whole nested structure
        inside = computer.yaml.construct_functor(nested)
        
        if tag == "titi/script":
            # Extract 'steps' from the mapping children
            children = getattr(box, 'children', [])
            for pair in children:
                # pair is a K >> V diagram
                if hasattr(pair, 'boxes') and len(pair.boxes) >= 2:
                    k_box, v_box = pair.boxes[0], pair.boxes[1]
                    k_val = getattr(k_box, 'value', None) or getattr(k_box, 'name', '')
                    if k_val == "steps":
                         # Found steps! Re-assign inside to be JUST the steps
                         inside = computer.yaml.construct_functor(v_box)
                         break
            
        start = Titi.read_stdin
        # Match inside domain
        n_in = len(inside.dom)
        if n_in == 0:
            start = start >> Discard()
        elif n_in > 1:
            start = start >> make_copy(n_in)
        
        # Match inside codomain to printer
        n_out = len(inside.cod)
        if n_out == 0:
            core = start >> inside
        else:
            if n_out > 1:
                inside = inside >> make_merge(n_out)
            core = start >> inside >> Titi.printer
        
        if len(core.cod) == 0:
            return core @ Data("")
        return core >> Data("")

    # 2. Handle Anchor
    if kind == "Anchor" or (kind and kind.startswith("Anchor(")):
        anchor_name = anchor_name or name.split("(")[1].split(")")[0]
        inside = computer.yaml.construct_functor(nested)
        return Program("anchor", (anchor_name, inside))

    # 3. Handle Alias
    if kind == "Alias":
        return Program("alias", (anchor_name,))

    # 4. Handle Scalar (Leaf)
    if kind == "Scalar":
        if not tag:
            if value is None or value == "":
                return closed.Id(Language)
            return Data(value)
        # Fall through to default tag handling if tagged

    # Special: Treat untagged sequences as pipelines (prefer >>)
    is_seq = (kind == "Sequence" or name == "Sequence") and not tag
    if is_seq:
          items = getattr(box, 'children', [])
          if not items and hasattr(nested, 'inside'): items = nested.inside
          if not items and isinstance(nested, list): items = nested
          if items:
              return sequential_compose(items)
    
    if kind == "Stream":
          items = getattr(box, 'children', [])
          if not items and hasattr(nested, 'inside'): items = nested.inside
          return Program("stream", (items,))

    if nested is None:
         inside = closed.Id(Language)
    else:
         inside = computer.yaml.construct_functor(nested)

    if kind == "Mapping" and not tag:
        # Detect Command Mapping (e.g. { sh: "ls" })
        children = getattr(box, 'children', [])
        for pair in children:
            # pair is K >> V diagram
            if hasattr(pair, 'boxes') and len(pair.boxes) >= 2:
                k_box, v_box = pair.boxes[0], pair.boxes[1]
                k_val = getattr(k_box, 'value', None) or getattr(k_box, 'name', '')
                if k_val == 'sh':
                    # Value might be a Scalar or a nested Diagram
                    val = getattr(v_box, 'value', None)
                    if val is None:
                         # Try extracting from subdiagram
                         v_args = extract_args(v_box)
                         if v_args: val = v_args[0]
                         
                    if val:
                        return Program("sh", ("-c", val))
                             
        return inside

    # Trace back algebraic ops
    if kind == "Δ": return copy
    if kind == "μ": return merge
    if kind == "ε": return discard

    if tag and kind not in ["Titi"]:
        if tag.lower() == "data":
             if hasattr(inside, 'name'):
                  return Data(inside.name)
             return Data(value)
        # Default: treat as a command named 'tag' with 'inside' as arguments
        args = extract_args(box)
        return Program(tag, args)

    return inside
