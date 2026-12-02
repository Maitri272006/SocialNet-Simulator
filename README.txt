SocialNet Simulator - COL106 Long Assignment 2
Maitri Bansal
2024EE10232

HOW TO RUN
  chmod +x run_SocialNet.sh
  ./run_SocialNet.sh
Then type commands (one per line) on stdin. Type EXIT to quit.

COMMANDS
  ADD_USER <username>
  ADD_FRIEND <username1> <username2>
  LIST_FRIENDS <username>
  SUGGEST_FRIENDS <username> <N>
  DEGREES_OF_SEPARATION <username1> <username2>
  ADD_POST <username> "<post content>"
  OUTPUT_POSTS <username> <N>        (N = -1 prints all posts)
  EXIT
Usernames and post contents are case-insensitive (stored in lowercase).

DATA STRUCTURES
- Graph: each user is a vertex; friends are stored in an adjacency list
  (vector<string>). unordered_map maps username -> user.
- AVL tree (implemented from scratch): each user's posts, keyed by a global
  creation timestamp. Supports LL, RR, LR, RL rotations.

FUNCTIONS
- tree::insert                 AVL insert by timestamp, O(log P)
- tree::reverseInorder         newest-first traversal, stops after N posts, O(log P + N)
- ADD_USER                     adds user if not already present
- ADD_FRIEND                   adds undirected edge; rejects missing users,
                               self-friendship and duplicate friendships
- LIST_FRIENDS                 friends sorted alphabetically, O(F log F)
- SUGGEST_FRIENDS              counts mutual friends of every friend-of-friend
                               (2-hop), sorts by count desc then name asc;
                               N = 0 prints nothing
- DEGREES_OF_SEPARATION        BFS shortest path, O(V + E); -1 if unreachable
- ADD_POST                     inserts post into the user's AVL tree
- OUTPUT_POSTS                 most recent N posts, reverse chronological,
                               one post per line

EXAMPLE
  ADD_USER Alice
  ADD_USER Bob
  ADD_FRIEND alice bob
  ADD_POST Alice "Hello world!"
  ADD_POST Alice "Second post"
  OUTPUT_POSTS alice -1
  EXIT
Output:
  second post
  hello world!
