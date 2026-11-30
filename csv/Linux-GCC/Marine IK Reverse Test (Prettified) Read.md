
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1512.75 | 0.119987 | 6992.78ms | 7351818 | 30 | 9.27778e+08 | 4.63477e+06 | 0.160401 | 3.32842 | 14.8298 | 3.05306 | 0.0103973 | 0.184176 | 0.000931357 | 1(Win) | true |
| simdjson (ondemand) | 906.095 | 0.272487 | 5405.54ms | 7351818 | 40 | 1.77825e+10 | 7.73787e+06 | 0.0408922 | 5.58907 | 26.2992 | 5.27564 | 0.0138658 | 0.435919 | 0.0033247 | 2(Loss) | true |
