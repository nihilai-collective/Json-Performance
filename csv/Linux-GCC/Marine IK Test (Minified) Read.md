
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 991.549 | 0.0708391 | 5503.44ms | 1834197 | 160 | 2.49879e+08 | 1.76414e+06 | 0.209921 | 5.09664 | 20.7572 | 3.8041 | 0.036435 | 0.118519 | 0.000717024 | 1(Win) | true |
| simdjson (ondemand) | 893.418 | 0.0927498 | 6076.53ms | 1834197 | 30 | 9.89304e+07 | 1.9579e+06 | 0.0927309 | 5.646 | 22.9046 | 3.75428 | 0.0303071 | 0.124905 | 0.000953733 | 2(Loss) | true |
