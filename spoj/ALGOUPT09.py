import sys

def solve():
    input_data = sys.stdin.read().splitlines()
    if not input_data:
        return

    iterator = iter(input_data)

    try:
        T_str = next(iterator)
        while not T_str.strip():
            T_str = next(iterator)
        T = int(T_str)
    except StopIteration:
        return

    for _ in range(T):
        while True:
            try:
                line = next(iterator).strip()
                if line:
                    break
            except StopIteration:
                return

        M, N = map(int, line.split())

        dictionary = {}
        for _ in range(M):
            jp = next(iterator).strip()
            pt = next(iterator).strip()
            dictionary[jp] = pt

        for _ in range(N):
            lyric_line = next(iterator)
            words = lyric_line.split(" ")
            translated_words = []
            for w in words:
                if w in dictionary:
                    translated_words.append(dictionary[w])
                else:
                    translated_words.append(w)
            print(" ".join(translated_words))

        print()

if __name__ == "__main__":
    solve()