from multiprocessing import Pool
import re
import time

def f(pattern):
    text = "abcdefghijklmno"
    return re.findall(pattern,text)

if __name__ == '__main__':
    pool = Pool(processes=40)              # start 4 worker processes
    st = time.time()
    result = pool.apply_async(f, r"abc")   
    ed = time.time()
    print("Time taken:"+ str(ed - st))
