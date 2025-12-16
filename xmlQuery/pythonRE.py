import time
import re
import multiprocessing

class Cache:
    def __init__(self):
        self.size = 0

def regexapi(pattern, text, cache):
    if re.match(pattern, text):
        cache.size += 1

def worker(pattern_text):
    patterns, texts = pattern_text
    local_cache = Cache()
    for i in range(10000000):  
        pattern = patterns[i % len(patterns)]
        text = texts[i % len(texts)]
        regexapi(pattern, text, local_cache)
    return local_cache.size

def main():
    start = time.time()

    patterns = ["a.*", "b.*", "12.456", "hello", "c.*d.*"]
    texts = ["aaaaaaaa", "bcdxyz", "123456", "hello world", "ccddee"]

    num_threads = 10
    pool = multiprocessing.Pool(num_threads)
    results = pool.map(worker, [(patterns, texts)] * num_threads)

    pool.close()
    pool.join()

    end = time.time()
    print("Time taken: {} seconds".format(end - start))

if __name__ == "__main__":
    main()

