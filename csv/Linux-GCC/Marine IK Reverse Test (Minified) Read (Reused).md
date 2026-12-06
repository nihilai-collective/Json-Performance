
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 484.241 | 0.130704 | 5750.27ms | 1834197 | 80 | 1.78336e+09 | 3.61231e+06 | 0.0701486 | 10.4714 | 50.9058 | 10.7878 | 0.0416671 | 0.315066 | 0.000966445 | 1(Win) | true |
| simdjson (ondemand) | 295.145 | 0.134388 | 9208.61ms | 1834197 | 30 | 1.90311e+09 | 5.92667e+06 | 0.137085 | 17.1604 | 94.3056 | 19.4388 | 0.0428685 | 0.767498 | 0.00215529 | 2(Loss) | true |
