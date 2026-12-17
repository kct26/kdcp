**Idea.** Put the elements that are removable in the first round into a queue. Keep the list as a doubly linked list: `pre[i]` and `nxt[i]` are the nearest positions on the left and right that are still present. Process the queue one round at a time: remove every element of the round, record its round number, and link its left and right neighbours to each other (`nxt[pre[i]] = nxt[i]`, `pre[nxt[i]] = pre[i]`). Only those neighbours can change status, so they are the only candidates for the next round: check each of them once and push the ones that are now removable.

**Complexity.** $O(n)$ time per test: each element is removed once and checked a constant number of times.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
