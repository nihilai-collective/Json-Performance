
----
### Github Events Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1164.91 | 0.0315528 | 5643.93ms | 53331 | 2560 | 485836 | 43660.4 | 0.0924567 | 4.37308 | 16.9101 | 3.34966 | 0.012762 | 2.4398e-05 | 8.51111e-06 | 1(Win) | true |
| simdjson (ondemand) | 483.206 | 0.0824961 | 6087.57ms | 53331 | 1280 | 9.65101e+06 | 105256 | 0.0414421 | 10.5765 | 38.4814 | 6.83283 | 0.0608057 | 5.35277e-05 | 3.33999e-05 | 2(Loss) | true |
