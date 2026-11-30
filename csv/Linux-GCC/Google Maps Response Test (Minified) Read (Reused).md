
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1596.86 | 0.0413286 | 1486.87ms | 11812 | 1280 | 10879.9 | 7054.32 | 0.0844181 | 3.19246 | 15.8153 | 2.97139 | 0.00331813 | 3.04246e-05 | 9.9872e-06 | 1(Win) | true |
| simdjson (ondemand) | 1224.54 | 0.0409818 | 1701.02ms | 11812 | 1280 | 18192.7 | 9199.24 | 0.165331 | 4.20506 | 18.1896 | 3.37259 | 0.00464021 | 6.13783e-05 | 3.17474e-05 | 2(Loss) | true |
