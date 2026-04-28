import urllib.request  # Updated for Python 3
import os
import re
import sys
import unicodedata
import getopt
from xml.dom import minidom

def usage():
    print("Usage:\npython3 rssgossip.py [-uh] <search-regexp>")

try:
    # Python 3 handles options slightly differently
    opts, args = getopt.getopt(sys.argv[1:], "uh", ["urls", "help"])
except getopt.GetoptError as err: # Updated catch syntax
    print(err)
    usage()
    sys.exit(2)

if not args:
    usage()
    sys.exit(2)

include_urls = False
for o, a in opts:
    if o == "-u":
        include_urls = True
    elif o in ("-h", "--help"):
        usage()
        sys.exit()

# Compile the regex
searcher = re.compile(args[0], re.IGNORECASE)

# Get feeds from environment variable (Set this in your C code!)
feed_env = os.environ.get('RSS_FEED')
if not feed_env:
    print("Error: RSS_FEED environment variable not set.", file=sys.stderr)
    sys.exit(1)

# Split the URLs (modern Python uses .split() on the string itself)
for url in feed_env.split():
    try:
        # Fetch and parse the XML
        with urllib.request.urlopen(url) as response:
            dom = minidom.parse(response)
            
        for node in dom.getElementsByTagName('item'): # Look at 'item' blocks
            title_node = node.getElementsByTagName('title')[0]
            txt = title_node.firstChild.wholeText
            
            if searcher.search(txt):
                # Clean up special characters for the terminal
                clean_txt = unicodedata.normalize('NFKD', txt).encode('ascii', 'ignore').decode('ascii')
                print(clean_txt)
                
                if include_urls:
                    link = node.getElementsByTagName('link')[0].firstChild.wholeText
                    print(f"\t{link}")
    except Exception as e:
        # If one feed fails, we just skip it
        continue
