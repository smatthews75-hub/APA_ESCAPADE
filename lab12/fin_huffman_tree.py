
import sys
import heapq


class Node:
    def __init__(self, freq, char=None, index=None,
                 left=None, right=None):
        self.freq = freq
        self.char = char
        self.index = index
        self.left = left
        self.right = right

    def __lt__(self, other):
        if self.freq != other.freq:
            return self.freq < other.freq

        if self.char is not None and other.char is not None:
            return (self.char, self.index) < (other.char, other.index)

        return False


c = int(sys.stdin.readline())

heap = []
chars = []

for i in range(c):
    line = sys.stdin.readline().rstrip("\r\n")
    char, freq = line.rsplit(" ", 1)

    chars.append(char)
    heap.append(Node(float(freq), char, i))

heapq.heapify(heap)

while len(heap) > 1:
    left = heapq.heappop(heap)
    right = heapq.heappop(heap)

    parent = Node(
        left.freq + right.freq,
        left=left,
        right=right
    )

    heapq.heappush(heap, parent)

codes = [""] * c

stack = [(heap[0], "")] if heap else []

while stack:
    node, code = stack.pop()

    if node.char is not None:
        codes[node.index] = code or "0"

    else:
        stack.append((node.right, code + "1"))
        stack.append((node.left, code + "0"))

for i in range(c):
    print(chars[i] + " " + codes[i])