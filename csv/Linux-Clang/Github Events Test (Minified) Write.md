
----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15059.5 | 0.27689 | 1117.47ms | 58581 | 2560 | 270115 | 3709.77 | 0.189762 | 0.33575 | 1.12668 | 0.156877 | 3.49943e-05 | 1.78372e-05 | 8.35515e-06 | 1(Win) | true |
| Glaze | 5006.31 | 0.190042 | 1857.4ms | 58581 | 2560 | 1.15137e+06 | 11159.4 | 0.293295 | 0.999077 | 2.62421 | 0.382052 | 5.75325e-05 | 2.89396e-05 | 1.36563e-05 | 2(Loss) | true |
