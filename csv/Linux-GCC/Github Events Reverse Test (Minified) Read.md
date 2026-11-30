
----
### Github Events Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 958.662 | 0.128623 | 6025.13ms | 53331 | 80 | 372523 | 53053.6 | 0.029113 | 5.273 | 19.26 | 3.79422 | 0.0165741 | 3.86736e-05 | 1.50007e-05 | 1(Win) | true |
| simdjson (ondemand) | 483.12 | 0.111077 | 5765.76ms | 53331 | 1280 | 1.75027e+07 | 105275 | 0.0422711 | 10.4848 | 36.9324 | 7.4722 | 0.0641677 | 0.000183377 | 9.65521e-05 | 2(Loss) | true |
