
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 799.293 | 0.204532 | 7533.28ms | 1834197 | 160 | 3.2057e+09 | 2.18847e+06 | 0.00049178 | 6.32951 | 25.9499 | 4.99299 | 0.0400708 | 0.112305 | 0.00078684 | 1(Win) | true |
| simdjson (ondemand) | 648.831 | 0.104944 | 9127.99ms | 1834197 | 160 | 1.28076e+09 | 2.69597e+06 | 0.102797 | 7.75898 | 31.2868 | 5.44976 | 0.0428547 | 0.118777 | 0.00454312 | 2(Loss) | true |
