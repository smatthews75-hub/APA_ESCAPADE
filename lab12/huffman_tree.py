
import sys
import heapq
from decimal import Decimal, getcontext

getcontext().prec = 100


def main():
    data = sys.stdin.buffer.read().decode().split()

    if not data:
        return

    c = int(data[0])

    syms = []
    freqs = []

    for i in range(c):
        syms.append(data[1 + 2 * i])
        freqs.append(Decimal(data[2 + 2 * i]))

    pq = []

    for i in range(c):
        heapq.heappush(pq, (freqs[i], syms[i], i))

    parent = [-1] * (2 * c - 1)
    bit = [0] * (2 * c - 1)

    node = c

    while len(pq) > 1:

        w1, ch1, a = heapq.heappop(pq)
        w2, ch2, b = heapq.heappop(pq)

        parent[a] = node
        bit[a] = 0

        parent[b] = node
        bit[b] = 1

        smallest_char = min(ch1, ch2)

        heapq.heappush(
            pq,
            (w1 + w2, smallest_char, node)
        )

        node += 1

    out = []

    for i in range(c):
        path = []
        v = i

        while parent[v] != -1:
            path.append(str(bit[v]))
            v = parent[v]

        path.reverse()

        code = "".join(path)
        out.append(f"{syms[i]} {code}")

    sys.stdout.write("\n".join(out))


main()