import os
import asyncio
import json
import hashlib
import hmac
import base64
import time
from urllib.parse import quote

async def _nc_request(host: str, port: int, request: str) -> str:
    """Make HTTP request using nc (netcat)"""
    proc = await asyncio.create_subprocess_exec(
        'nc', host, str(port),
        stdin=asyncio.subprocess.PIPE,
        stdout=asyncio.subprocess.PIPE,
        stderr=asyncio.subprocess.PIPE
    )
    
    stdout, _ = await proc.communicate(request.encode())
    return stdout.decode()

def _oauth1_signature(method: str, url: str, params: dict, consumer_secret: str, token_secret: str) -> str:
    """Generate OAuth 1.0a signature"""
    # Sort parameters
    sorted_params = sorted(params.items())
    param_string = '&'.join(f"{quote(str(k), safe='')}={quote(str(v), safe='')}" for k, v in sorted_params)
    
    # Create signature base string
    base_string = f"{method}&{quote(url, safe='')}&{quote(param_string, safe='')}"
    
    # Create signing key
    signing_key = f"{quote(consumer_secret, safe='')}&{quote(token_secret, safe='')}"
    
    # Generate signature
    signature = base64.b64encode(
        hmac.new(signing_key.encode(), base_string.encode(), hashlib.sha1).digest()
    ).decode()
    
    return signature

def _build_oauth_header(method: str, url: str, params: dict, api_key: str, api_secret: str, 
                        access_token: str, access_secret: str) -> str:
    """Build OAuth 1.0a authorization header"""
    oauth_params = {
        'oauth_consumer_key': api_key,
        'oauth_token': access_token,
        'oauth_signature_method': 'HMAC-SHA1',
        'oauth_timestamp': str(int(time.time())),
        'oauth_nonce': base64.b64encode(os.urandom(32)).decode(),
        'oauth_version': '1.0'
    }
    
    # Combine with request params for signature
    all_params = {**oauth_params, **params}
    signature = _oauth1_signature(method, url, all_params, api_secret, access_secret)
    oauth_params['oauth_signature'] = signature
    
    # Build header
    header_parts = [f'{quote(k, safe="")}="{quote(v, safe="")}"' for k, v in sorted(oauth_params.items())]
    return 'OAuth ' + ', '.join(header_parts)

async def post_tweet_fn(text) -> str:
    """Post a tweet using nc and X API v2"""
    api_key = os.environ.get("X_API_KEY")
    api_secret = os.environ.get("X_API_SECRET")
    access_token = os.environ.get("X_ACCESS_TOKEN")
    access_secret = os.environ.get("X_ACCESS_SECRET")
    
    # Mock mode if credentials missing
    if not all([api_key, api_secret, access_token, access_secret]):
        print(f"[MOCK] Posting tweet: {text}")
        return "mock_id_123"
    
    # Prepare request
    url = "https://api.twitter.com/2/tweets"
    method = "POST"
    body = json.dumps({"text": str(text)})
    
    # Build OAuth header
    auth_header = _build_oauth_header(method, url, {}, api_key, api_secret, access_token, access_secret)
    
    # Build HTTP request
    request = f"""POST /2/tweets HTTP/1.1\r
Host: api.twitter.com\r
Authorization: {auth_header}\r
Content-Type: application/json\r
Content-Length: {len(body)}\r
\r
{body}"""
    
    try:
        response = await _nc_request("api.twitter.com", 443, request)
        # Parse response (simplified - just extract ID from JSON)
        if '"id"' in response:
            # Extract tweet ID from response
            import re
            match = re.search(r'"id"\s*:\s*"(\d+)"', response)
            if match:
                return match.group(1)
        return "posted"
    except Exception as e:
        print(f"[ERROR] Failed to post tweet: {e}")
        return f"error: {e}"

async def get_mentions_fn(arg) -> list[str]:
    """Get mentions using nc and X API v2"""
    api_key = os.environ.get("X_API_KEY")
    api_secret = os.environ.get("X_API_SECRET")
    access_token = os.environ.get("X_ACCESS_TOKEN")
    access_secret = os.environ.get("X_ACCESS_SECRET")
    
    # Mock mode if credentials missing
    if not all([api_key, api_secret, access_token, access_secret]):
        print(f"[MOCK] Getting mentions")
        return ["mock mention 1", "mock mention 2"]
    
    # Get user ID first
    user_id = await _get_user_id(api_key, api_secret, access_token, access_secret)
    if not user_id:
        print("[ERROR] Could not get user ID for mentions")
        return []
    
    # Fetch mentions
    url = f"https://api.twitter.com/2/users/{user_id}/mentions"
    method = "GET"
    params = {"max_results": "100", "tweet.fields": "text,author_id,created_at"}
    
    auth_header = _build_oauth_header(method, url, params, api_key, api_secret, access_token, access_secret)
    
    # Build query string
    query_string = "&".join(f"{k}={v}" for k, v in params.items())
    
    request = f"""GET /2/users/{user_id}/mentions?{query_string} HTTP/1.1\r
Host: api.twitter.com\r
Authorization: {auth_header}\r
\r
"""
    
    try:
        response = await _nc_request("api.twitter.com", 443, request)
        
        # Parse mentions from response
        import re
        
        # Extract tweet text from JSON response
        # Pattern: "text":"content"
        mentions = []
        text_matches = re.findall(r'"text"\s*:\s*"([^"]*)"', response)
        
        for text in text_matches:
            # Unescape JSON strings
            text = text.replace(r'\n', '\n').replace(r'\"', '"').replace(r'\\', '\\')
            mentions.append(text)
        
        print(f"[INFO] Found {len(mentions)} mentions")
        return mentions
        
    except Exception as e:
        print(f"[ERROR] Failed to get mentions: {e}")
        return []


async def _get_user_id(api_key: str, api_secret: str, access_token: str, access_secret: str) -> str:
    """Get the authenticated user's ID"""
    url = "https://api.twitter.com/2/users/me"
    method = "GET"
    
    auth_header = _build_oauth_header(method, url, {}, api_key, api_secret, access_token, access_secret)
    
    request = f"""GET /2/users/me HTTP/1.1\r
Host: api.twitter.com\r
Authorization: {auth_header}\r
\r
"""
    
    try:
        response = await _nc_request("api.twitter.com", 443, request)
        import re
        match = re.search(r'"id"\s*:\s*"(\d+)"', response)
        if match:
            return match.group(1)
    except Exception as e:
        print(f"[ERROR] Failed to get user ID: {e}")
    return None

async def _get_user_tweets(user_id: str, api_key: str, api_secret: str, access_token: str, access_secret: str, max_results: int = 100) -> list[str]:
    """Get all tweet IDs for a user"""
    url = f"https://api.twitter.com/2/users/{user_id}/tweets"
    method = "GET"
    params = {"max_results": str(max_results)}
    
    auth_header = _build_oauth_header(method, url, params, api_key, api_secret, access_token, access_secret)
    
    request = f"""GET /2/users/{user_id}/tweets?max_results={max_results} HTTP/1.1\r
Host: api.twitter.com\r
Authorization: {auth_header}\r
\r
"""
    
    try:
        response = await _nc_request("api.twitter.com", 443, request)
        # Extract all tweet IDs from response
        import re
        tweet_ids = re.findall(r'"id"\s*:\s*"(\d+)"', response)
        return tweet_ids
    except Exception as e:
        print(f"[ERROR] Failed to get tweets: {e}")
        return []

async def _delete_tweet(tweet_id: str, api_key: str, api_secret: str, access_token: str, access_secret: str) -> bool:
    """Delete a single tweet"""
    url = f"https://api.twitter.com/2/tweets/{tweet_id}"
    method = "DELETE"
    
    auth_header = _build_oauth_header(method, url, {}, api_key, api_secret, access_token, access_secret)
    
    request = f"""DELETE /2/tweets/{tweet_id} HTTP/1.1\r
Host: api.twitter.com\r
Authorization: {auth_header}\r
\r
"""
    
    try:
        response = await _nc_request("api.twitter.com", 443, request)
        # Check for success (200 or 204 status code)
        if "200 OK" in response or "204 No Content" in response:
            return True
        print(f"[WARN] Delete response for {tweet_id}: {response[:200]}")
        return False
    except Exception as e:
        print(f"[ERROR] Failed to delete tweet {tweet_id}: {e}")
        return False

async def delete_all_tweets_fn(arg) -> str:
    """Delete all tweets from the authenticated user's account"""
    api_key = os.environ.get("X_API_KEY")
    api_secret = os.environ.get("X_API_SECRET")
    access_token = os.environ.get("X_ACCESS_TOKEN")
    access_secret = os.environ.get("X_ACCESS_SECRET")
    
    # Mock mode if credentials missing
    if not all([api_key, api_secret, access_token, access_secret]):
        print(f"[MOCK] Would delete all tweets")
        return "mock: deleted 0 tweets"
    
    # Get user ID
    user_id = await _get_user_id(api_key, api_secret, access_token, access_secret)
    if not user_id:
        return "error: could not get user ID"
    
    print(f"[INFO] Found user ID: {user_id}")
    
    # Get all tweets (paginated)
    all_tweet_ids = []
    max_results = 100  # X API max per request
    
    # For simplicity, just get first page
    # In production, you'd loop with pagination tokens
    tweet_ids = await _get_user_tweets(user_id, api_key, api_secret, access_token, access_secret, max_results)
    all_tweet_ids.extend(tweet_ids)
    
    print(f"[INFO] Found {len(all_tweet_ids)} tweets to delete")
    
    # Delete each tweet
    deleted_count = 0
    failed_count = 0
    
    for tweet_id in all_tweet_ids:
        success = await _delete_tweet(tweet_id, api_key, api_secret, access_token, access_secret)
        if success:
            deleted_count += 1
            print(f"[INFO] Deleted tweet {tweet_id} ({deleted_count}/{len(all_tweet_ids)})")
        else:
            failed_count += 1
        
        # Rate limiting: wait between deletes
        await asyncio.sleep(0.5)
    
    result = f"deleted {deleted_count} tweets"
    if failed_count > 0:
        result += f", {failed_count} failed"
    
    return result

