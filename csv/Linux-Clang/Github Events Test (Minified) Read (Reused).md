
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1623.26 | 0.0452553 | 4423.59ms | 53331 | 1280 | 257357 | 31332.3 | 0.0140026 | 3.11864 | 11.4113 | 2.19212 | 0.00932921 | 4.89865e-05 | 3.25356e-05 | 1(Win) | true |
| simdjson (ondemand) | 1184.15 | 0.040896 | 5612.87ms | 53331 | 4890 | 1.50875e+06 | 42950.9 | 0.0263655 | 4.28713 | 16.6112 | 2.98616 | 0.0168097 | 5.18811e-05 | 3.47178e-05 | 2(Loss) | true |
