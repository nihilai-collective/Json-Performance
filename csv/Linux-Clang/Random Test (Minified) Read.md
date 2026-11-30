
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1201.97 | 0.0544487 | 8555.12ms | 409725 | 40 | 1.25324e+06 | 325087 | 0.0526367 | 4.20268 | 18.6824 | 3.58041 | 0.00963872 | 0.0184294 | 4.26506e-05 | 1(Win) | true |
| simdjson (ondemand) | 982.064 | 0.143683 | 5155.33ms | 409725 | 40 | 1.3073e+07 | 397880 | 0.061782 | 5.12453 | 21.0602 | 3.76273 | 0.017143 | 0.0366373 | 3.95387e-05 | 2(Loss) | true |
