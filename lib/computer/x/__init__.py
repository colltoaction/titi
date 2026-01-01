from .. import set_anchor
from .client import post_tweet_fn, get_mentions_fn, delete_all_tweets_fn

# Register the processes as anchors so they can be executed by the runtime
set_anchor("post_tweet", post_tweet_fn)
set_anchor("get_mentions", get_mentions_fn)
set_anchor("delete_all_tweets", delete_all_tweets_fn)
