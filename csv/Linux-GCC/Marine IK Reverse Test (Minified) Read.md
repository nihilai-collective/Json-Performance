
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 441.431 | 0.0958275 | 5972.1ms | 1834197 | 40 | 5.76775e+08 | 3.96262e+06 | 0.215571 | 11.4576 | 55.8966 | 12.0106 | 0.0399605 | 0.333493 | 0.00546855 | 1(Win) | true |
| simdjson (ondemand) | 265.752 | 0.0756812 | 9913.78ms | 1834197 | 40 | 9.92605e+08 | 6.58219e+06 | 0.058553 | 19.0098 | 101.335 | 20.9921 | 0.0539968 | 0.790291 | 0.00863289 | 2(Loss) | true |
