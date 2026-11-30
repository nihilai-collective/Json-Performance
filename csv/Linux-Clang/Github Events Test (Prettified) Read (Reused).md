
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2873.91 | 0.111174 | 2631.86ms | 65103 | 4890 | 2.82078e+06 | 21603.7 | 0.0394692 | 0.860338 | 1(Win) | true |
| Jsonifier (two-stage) | 2277.86 | 0.0827016 | 3214.2ms | 65103 | 4890 | 2.48477e+06 | 27256.8 | 0.671221 | 1.08572 | 2(Loss) | true |
| Glaze | 1790.61 | 0.254733 | 4042.89ms | 65103 | 640 | 4.99286e+06 | 34673.7 | 0.183178 | 1.38152 | 3(Loss) | true |
| simdjson (ondemand) | 1265.94 | 0.0918563 | 5428.27ms | 65103 | 2560 | 5.19555e+06 | 49044.1 | 0.245381 | 1.95447 | 4(Loss) | true |
