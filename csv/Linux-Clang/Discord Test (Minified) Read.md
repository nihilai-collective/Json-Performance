
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2304.55 | 0.160618 | 2404.06ms | 56369 | 1280 | 1.79684e+06 | 23326.7 | 0.0571191 | 1.07301 | 1(Win) | true |
| Jsonifier (two-stage) | 1830.05 | 0.0800932 | 2945.78ms | 56369 | 4890 | 2.70679e+06 | 29374.9 | 0.412378 | 1.35154 | 2(Loss) | true |
| Glaze | 1488.37 | 0.308788 | 3592.94ms | 56369 | 160 | 1.99022e+06 | 36118.6 | 0.0207346 | 1.6621 | 3(Loss) | true |
| simdjson (ondemand) | 790.149 | 0.0858439 | 6807.73ms | 56369 | 2560 | 8.73216e+06 | 68034.8 | 0.0115449 | 3.13198 | 4(Loss) | true |
