
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3037.4 | 0.429002 | 2111.97ms | 56369 | 2560 | 1.47583e+07 | 17698.6 | 0.203121 | 0.81379 | 1(Win) | true |
| Jsonifier (two-stage) | 2685.14 | 0.104713 | 2388.31ms | 56369 | 1280 | 562552 | 20020.5 | 0.0946182 | 0.920843 | 2(Loss) | true |
| Glaze | 2070.09 | 0.209616 | 3007.49ms | 56369 | 160 | 474100 | 25968.8 | 0.0354879 | 1.19485 | 3(Loss) | true |
| simdjson (ondemand) | 962.494 | 0.0511566 | 6166.31ms | 56369 | 2560 | 2.08991e+06 | 55852.5 | 0.196818 | 2.57105 | 4(Loss) | true |
