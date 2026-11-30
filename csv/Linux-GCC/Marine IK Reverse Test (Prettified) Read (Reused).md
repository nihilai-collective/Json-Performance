
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1596.14 | 0.0956333 | 7037.12ms | 7351818 | 80 | 1.41175e+09 | 4.39263e+06 | 0.440444 | 3.16949 | 14.0865 | 2.88045 | 0.0101705 | 0.179428 | 0.000928745 | 1(Win) | true |
| simdjson (ondemand) | 938.768 | 0.0801159 | 5468.08ms | 7351818 | 30 | 1.07407e+09 | 7.46855e+06 | 0.260231 | 5.39326 | 25.5551 | 5.10269 | 0.0135655 | 0.430605 | 0.00113688 | 2(Loss) | true |
