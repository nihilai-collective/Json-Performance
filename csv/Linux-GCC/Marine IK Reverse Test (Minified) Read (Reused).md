
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 467.923 | 0.0400297 | 5965.42ms | 1834197 | 80 | 1.79142e+08 | 3.73828e+06 | 0.0428117 | 10.8068 | 52.9165 | 11.3184 | 0.0389194 | 0.314697 | 0.00244694 | 1(Win) | true |
| simdjson (ondemand) | 276.51 | 0.0426963 | 9895.74ms | 1834197 | 80 | 5.83634e+08 | 6.32608e+06 | 0.192852 | 18.2756 | 98.3538 | 20.2993 | 0.0527473 | 0.768818 | 0.00172335 | 2(Loss) | true |
