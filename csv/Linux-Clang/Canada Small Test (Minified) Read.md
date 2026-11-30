
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 862.754 | 0.0988363 | 1249.41ms | 4630 | 1280 | 32751.5 | 5117.93 | 0.0113584 | 5.89663 | 27.4123 | 5.65486 | 0.00669175 | 0.000105629 | 4.47152e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 793.991 | 0.385616 | 1306.14ms | 4630 | 80 | 36790.2 | 5561.16 | 0.13939 | 6.41578 | 30.2151 | 6.11728 | 0.00677916 | 5.12959e-05 | 1.34989e-05 | 2(Loss) | true |
| simdjson (ondemand) | 751.243 | 0.178304 | 1332.15ms | 4630 | 640 | 70291.7 | 5877.61 | 0.0159212 | 6.75798 | 31.5065 | 5.5054 | 0.00247671 | 7.4919e-05 | 2.53105e-05 | 3(Loss) | true |
| Glaze | 742.702 | 0.0952151 | 1335.52ms | 4630 | 2560 | 82032.3 | 5945.2 | 0.0181442 | 6.82365 | 31.3341 | 6.07668 | 0.00391005 | 7.57627e-05 | 1.94891e-05 | 4(Loss) | true |
