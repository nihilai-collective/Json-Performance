
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2181.4 | 0.227588 | 948.86ms | 4857 | 2560 | 59786.8 | 2123.41 | 0.577831 | 2.35719 | 8.91497 | 1.77201 | 0.000922959 | 0.000207416 | 0.00014179 | 1(Win) | true |
| Glaze | 1684.39 | 0.10461 | 1018.13ms | 4857 | 4890 | 40467 | 2749.95 | 0.37616 | 3.04537 | 12.1609 | 2.33069 | 0.00111146 | 7.95344e-05 | 2.93044e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1626.35 | 0.152018 | 1024.94ms | 4857 | 4890 | 91665.6 | 2848.09 | 0.0641324 | 3.15354 | 12.7797 | 2.16114 | 0.00106279 | 0.000115786 | 5.00616e-05 | 3(Loss) | true |
| simdjson (ondemand) | 780.882 | 0.188342 | 1335.37ms | 4857 | 1280 | 159761 | 5931.75 | 0.403338 | 6.5043 | 23.3531 | 3.89623 | 0.00328537 | 0.000105518 | 3.57088e-05 | 4(Loss) | true |
