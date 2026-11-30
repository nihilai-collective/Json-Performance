
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 625.184 | 0.0631484 | 848.885ms | 905 | 4890 | 3716.35 | 1380.51 | 0.284689 | 8.43205 | 36.6829 | 6.58011 | 0.00538454 | 0.000157498 | 5.73953e-05 | 1(Win) | true |
| simdjson (ondemand) | 509.527 | 0.13478 | 881.502ms | 905 | 80 | 416.972 | 1693.88 | 0.147809 | 10.1894 | 49.8851 | 9.69613 | 0.0369061 | 0.000138122 | 0 | 2(Loss) | true |
