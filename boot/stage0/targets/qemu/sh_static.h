// Auto-generated static shell grammar tables
#include "automata.h"

// Rules
typedef struct { char *name; int start_state_id; int end_state_id; } StaticRule;
static const StaticRule static_rules[] = {
    { "sh_program", 0, 1 },
    { "compound_list", 2, 13 },
    { "term", 14, 21 },
    { "pipeline", 22, 29 },
    { "command", 34, 35 },
    { "simple_command", 36, 43 },
    { "cmd_word", 44, 45 },
    { "cmd_suffix", 52, 53 },
    { "redirect", 62, 63 },
    { "separator_op", 68, 69 },
    { "separator", 74, 75 },
    { "IDENTIFIER", 78, 79 },
    { "newline", 80, 83 },
};
static const int static_rule_count = 13;

// Transitions
typedef struct { int type; int val; int target_id; const char *rule_name; } StaticTransition;
static const StaticTransition static_transitions[] = {
    { 2, 0, 1, "compound_list" }, // Idx 0 (From State 0)
    { 2, 0, 3, "term" }, // Idx 1 (From State 2)
    { 1, 0, 8, NULL }, // Idx 2 (From State 3)
    { 2, 0, 5, "separator" }, // Idx 3 (From State 4)
    { 1, 0, 6, NULL }, // Idx 4 (From State 5)
    { 2, 0, 7, "term" }, // Idx 5 (From State 6)
    { 1, 0, 8, NULL }, // Idx 6 (From State 7)
    { 1, 0, 9, NULL }, // Idx 7 (From State 7)
    { 1, 0, 4, NULL }, // Idx 8 (From State 8)
    { 1, 0, 9, NULL }, // Idx 9 (From State 8)
    { 1, 0, 12, NULL }, // Idx 10 (From State 9)
    { 2, 0, 11, "separator" }, // Idx 11 (From State 10)
    { 1, 0, 13, NULL }, // Idx 12 (From State 11)
    { 1, 0, 10, NULL }, // Idx 13 (From State 12)
    { 1, 0, 13, NULL }, // Idx 14 (From State 12)
    { 2, 0, 15, "pipeline" }, // Idx 15 (From State 14)
    { 1, 0, 20, NULL }, // Idx 16 (From State 15)
    { 2, 0, 17, "separator_op" }, // Idx 17 (From State 16)
    { 1, 0, 18, NULL }, // Idx 18 (From State 17)
    { 2, 0, 19, "term" }, // Idx 19 (From State 18)
    { 1, 0, 21, NULL }, // Idx 20 (From State 19)
    { 1, 0, 16, NULL }, // Idx 21 (From State 20)
    { 1, 0, 21, NULL }, // Idx 22 (From State 20)
    { 2, 0, 23, "command" }, // Idx 23 (From State 22)
    { 1, 0, 28, NULL }, // Idx 24 (From State 23)
    { 0, 124, 25, NULL }, // Idx 25 (From State 24)
    { 1, 0, 26, NULL }, // Idx 26 (From State 25)
    { 2, 0, 27, "command" }, // Idx 27 (From State 26)
    { 1, 0, 28, NULL }, // Idx 28 (From State 27)
    { 1, 0, 29, NULL }, // Idx 29 (From State 27)
    { 1, 0, 24, NULL }, // Idx 30 (From State 28)
    { 1, 0, 29, NULL }, // Idx 31 (From State 28)
    { 2, 0, 31, "simple_command" }, // Idx 32 (From State 30)
    { 1, 0, 35, NULL }, // Idx 33 (From State 31)
    { 2, 0, 33, "compound_command" }, // Idx 34 (From State 32)
    { 1, 0, 35, NULL }, // Idx 35 (From State 33)
    { 1, 0, 30, NULL }, // Idx 36 (From State 34)
    { 1, 0, 32, NULL }, // Idx 37 (From State 34)
    { 2, 0, 37, "cmd_word" }, // Idx 38 (From State 36)
    { 1, 0, 40, NULL }, // Idx 39 (From State 37)
    { 2, 0, 39, "cmd_suffix" }, // Idx 40 (From State 38)
    { 1, 0, 41, NULL }, // Idx 41 (From State 39)
    { 1, 0, 38, NULL }, // Idx 42 (From State 40)
    { 1, 0, 41, NULL }, // Idx 43 (From State 40)
    { 1, 0, 42, NULL }, // Idx 44 (From State 41)
    { 3, 0, 43, "exec_cmd" }, // Idx 45 (From State 42)
    { 2, 0, 45, "IDENTIFIER" }, // Idx 46 (From State 44)
    { 2, 0, 47, "IDENTIFIER" }, // Idx 47 (From State 46)
    { 1, 0, 51, NULL }, // Idx 48 (From State 47)
    { 2, 0, 49, "redirect" }, // Idx 49 (From State 48)
    { 1, 0, 51, NULL }, // Idx 50 (From State 49)
    { 1, 0, 46, NULL }, // Idx 51 (From State 50)
    { 1, 0, 48, NULL }, // Idx 52 (From State 50)
    { 1, 0, 52, NULL }, // Idx 53 (From State 51)
    { 1, 0, 53, NULL }, // Idx 54 (From State 51)
    { 1, 0, 50, NULL }, // Idx 55 (From State 52)
    { 0, 60, 55, NULL }, // Idx 56 (From State 54)
    { 1, 0, 56, NULL }, // Idx 57 (From State 55)
    { 2, 0, 57, "IDENTIFIER" }, // Idx 58 (From State 56)
    { 1, 0, 63, NULL }, // Idx 59 (From State 57)
    { 0, 62, 59, NULL }, // Idx 60 (From State 58)
    { 1, 0, 60, NULL }, // Idx 61 (From State 59)
    { 2, 0, 61, "IDENTIFIER" }, // Idx 62 (From State 60)
    { 1, 0, 63, NULL }, // Idx 63 (From State 61)
    { 1, 0, 54, NULL }, // Idx 64 (From State 62)
    { 1, 0, 58, NULL }, // Idx 65 (From State 62)
    { 0, 38, 65, NULL }, // Idx 66 (From State 64)
    { 1, 0, 69, NULL }, // Idx 67 (From State 65)
    { 0, 59, 67, NULL }, // Idx 68 (From State 66)
    { 1, 0, 69, NULL }, // Idx 69 (From State 67)
    { 1, 0, 64, NULL }, // Idx 70 (From State 68)
    { 1, 0, 66, NULL }, // Idx 71 (From State 68)
    { 2, 0, 71, "newline" }, // Idx 72 (From State 70)
    { 1, 0, 75, NULL }, // Idx 73 (From State 71)
    { 2, 0, 73, "separator_op" }, // Idx 74 (From State 72)
    { 1, 0, 75, NULL }, // Idx 75 (From State 73)
    { 1, 0, 70, NULL }, // Idx 76 (From State 74)
    { 1, 0, 72, NULL }, // Idx 77 (From State 74)
    { 0, 97, 77, NULL }, // Idx 78 (From State 76)
    { 0, 98, 77, NULL }, // Idx 79 (From State 76)
    { 0, 99, 77, NULL }, // Idx 80 (From State 76)
    { 0, 100, 77, NULL }, // Idx 81 (From State 76)
    { 0, 101, 77, NULL }, // Idx 82 (From State 76)
    { 0, 102, 77, NULL }, // Idx 83 (From State 76)
    { 0, 103, 77, NULL }, // Idx 84 (From State 76)
    { 0, 104, 77, NULL }, // Idx 85 (From State 76)
    { 0, 105, 77, NULL }, // Idx 86 (From State 76)
    { 0, 106, 77, NULL }, // Idx 87 (From State 76)
    { 0, 107, 77, NULL }, // Idx 88 (From State 76)
    { 0, 108, 77, NULL }, // Idx 89 (From State 76)
    { 0, 109, 77, NULL }, // Idx 90 (From State 76)
    { 0, 110, 77, NULL }, // Idx 91 (From State 76)
    { 0, 111, 77, NULL }, // Idx 92 (From State 76)
    { 0, 112, 77, NULL }, // Idx 93 (From State 76)
    { 0, 113, 77, NULL }, // Idx 94 (From State 76)
    { 0, 114, 77, NULL }, // Idx 95 (From State 76)
    { 0, 115, 77, NULL }, // Idx 96 (From State 76)
    { 0, 116, 77, NULL }, // Idx 97 (From State 76)
    { 0, 117, 77, NULL }, // Idx 98 (From State 76)
    { 0, 118, 77, NULL }, // Idx 99 (From State 76)
    { 0, 119, 77, NULL }, // Idx 100 (From State 76)
    { 0, 120, 77, NULL }, // Idx 101 (From State 76)
    { 0, 121, 77, NULL }, // Idx 102 (From State 76)
    { 0, 122, 77, NULL }, // Idx 103 (From State 76)
    { 0, 65, 77, NULL }, // Idx 104 (From State 76)
    { 0, 66, 77, NULL }, // Idx 105 (From State 76)
    { 0, 67, 77, NULL }, // Idx 106 (From State 76)
    { 0, 68, 77, NULL }, // Idx 107 (From State 76)
    { 0, 69, 77, NULL }, // Idx 108 (From State 76)
    { 0, 70, 77, NULL }, // Idx 109 (From State 76)
    { 0, 71, 77, NULL }, // Idx 110 (From State 76)
    { 0, 72, 77, NULL }, // Idx 111 (From State 76)
    { 0, 73, 77, NULL }, // Idx 112 (From State 76)
    { 0, 74, 77, NULL }, // Idx 113 (From State 76)
    { 0, 75, 77, NULL }, // Idx 114 (From State 76)
    { 0, 76, 77, NULL }, // Idx 115 (From State 76)
    { 0, 77, 77, NULL }, // Idx 116 (From State 76)
    { 0, 78, 77, NULL }, // Idx 117 (From State 76)
    { 0, 79, 77, NULL }, // Idx 118 (From State 76)
    { 0, 80, 77, NULL }, // Idx 119 (From State 76)
    { 0, 81, 77, NULL }, // Idx 120 (From State 76)
    { 0, 82, 77, NULL }, // Idx 121 (From State 76)
    { 0, 83, 77, NULL }, // Idx 122 (From State 76)
    { 0, 84, 77, NULL }, // Idx 123 (From State 76)
    { 0, 85, 77, NULL }, // Idx 124 (From State 76)
    { 0, 86, 77, NULL }, // Idx 125 (From State 76)
    { 0, 87, 77, NULL }, // Idx 126 (From State 76)
    { 0, 88, 77, NULL }, // Idx 127 (From State 76)
    { 0, 89, 77, NULL }, // Idx 128 (From State 76)
    { 0, 90, 77, NULL }, // Idx 129 (From State 76)
    { 0, 48, 77, NULL }, // Idx 130 (From State 76)
    { 0, 49, 77, NULL }, // Idx 131 (From State 76)
    { 0, 50, 77, NULL }, // Idx 132 (From State 76)
    { 0, 51, 77, NULL }, // Idx 133 (From State 76)
    { 0, 52, 77, NULL }, // Idx 134 (From State 76)
    { 0, 53, 77, NULL }, // Idx 135 (From State 76)
    { 0, 54, 77, NULL }, // Idx 136 (From State 76)
    { 0, 55, 77, NULL }, // Idx 137 (From State 76)
    { 0, 56, 77, NULL }, // Idx 138 (From State 76)
    { 0, 57, 77, NULL }, // Idx 139 (From State 76)
    { 0, 46, 77, NULL }, // Idx 140 (From State 76)
    { 0, 47, 77, NULL }, // Idx 141 (From State 76)
    { 0, 95, 77, NULL }, // Idx 142 (From State 76)
    { 0, 92, 77, NULL }, // Idx 143 (From State 76)
    { 0, 45, 77, NULL }, // Idx 144 (From State 76)
    { 1, 0, 78, NULL }, // Idx 145 (From State 77)
    { 1, 0, 79, NULL }, // Idx 146 (From State 77)
    { 1, 0, 76, NULL }, // Idx 147 (From State 78)
    { 0, 92, 81, NULL }, // Idx 148 (From State 80)
    { 1, 0, 82, NULL }, // Idx 149 (From State 81)
    { 0, 110, 83, NULL }, // Idx 150 (From State 82)
};

// States
typedef struct { int id; int trans_offset; int trans_count; int is_final; } StaticState;
static const StaticState static_states[] = {
    { 0, 0, 1, 0 },
    { 1, 1, 0, 0 },
    { 2, 1, 1, 0 },
    { 3, 2, 1, 0 },
    { 4, 3, 1, 0 },
    { 5, 4, 1, 0 },
    { 6, 5, 1, 0 },
    { 7, 6, 2, 0 },
    { 8, 8, 2, 0 },
    { 9, 10, 1, 0 },
    { 10, 11, 1, 0 },
    { 11, 12, 1, 0 },
    { 12, 13, 2, 0 },
    { 13, 15, 0, 0 },
    { 14, 15, 1, 0 },
    { 15, 16, 1, 0 },
    { 16, 17, 1, 0 },
    { 17, 18, 1, 0 },
    { 18, 19, 1, 0 },
    { 19, 20, 1, 0 },
    { 20, 21, 2, 0 },
    { 21, 23, 0, 0 },
    { 22, 23, 1, 0 },
    { 23, 24, 1, 0 },
    { 24, 25, 1, 0 },
    { 25, 26, 1, 0 },
    { 26, 27, 1, 0 },
    { 27, 28, 2, 0 },
    { 28, 30, 2, 0 },
    { 29, 32, 0, 0 },
    { 30, 32, 1, 0 },
    { 31, 33, 1, 0 },
    { 32, 34, 1, 0 },
    { 33, 35, 1, 0 },
    { 34, 36, 2, 0 },
    { 35, 38, 0, 0 },
    { 36, 38, 1, 0 },
    { 37, 39, 1, 0 },
    { 38, 40, 1, 0 },
    { 39, 41, 1, 0 },
    { 40, 42, 2, 0 },
    { 41, 44, 1, 0 },
    { 42, 45, 1, 0 },
    { 43, 46, 0, 0 },
    { 44, 46, 1, 0 },
    { 45, 47, 0, 0 },
    { 46, 47, 1, 0 },
    { 47, 48, 1, 0 },
    { 48, 49, 1, 0 },
    { 49, 50, 1, 0 },
    { 50, 51, 2, 0 },
    { 51, 53, 2, 0 },
    { 52, 55, 1, 0 },
    { 53, 56, 0, 0 },
    { 54, 56, 1, 0 },
    { 55, 57, 1, 0 },
    { 56, 58, 1, 0 },
    { 57, 59, 1, 0 },
    { 58, 60, 1, 0 },
    { 59, 61, 1, 0 },
    { 60, 62, 1, 0 },
    { 61, 63, 1, 0 },
    { 62, 64, 2, 0 },
    { 63, 66, 0, 0 },
    { 64, 66, 1, 0 },
    { 65, 67, 1, 0 },
    { 66, 68, 1, 0 },
    { 67, 69, 1, 0 },
    { 68, 70, 2, 0 },
    { 69, 72, 0, 0 },
    { 70, 72, 1, 0 },
    { 71, 73, 1, 0 },
    { 72, 74, 1, 0 },
    { 73, 75, 1, 0 },
    { 74, 76, 2, 0 },
    { 75, 78, 0, 0 },
    { 76, 78, 67, 0 },
    { 77, 145, 2, 0 },
    { 78, 147, 1, 0 },
    { 79, 148, 0, 0 },
    { 80, 148, 1, 0 },
    { 81, 149, 1, 0 },
    { 82, 150, 1, 0 },
    { 83, 151, 0, 0 },
};
static const int static_state_count = 84;
