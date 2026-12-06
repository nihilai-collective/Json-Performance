
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4282.19 | 0.275535 | 4461.42ms | 183677 | 320 | 4.0652e+06 | 40906.2 | 0.165882 | 0.577816 | 1(Win) | true |
| Jsonifier (two-stage) | 4111.66 | 0.548316 | 4371.94ms | 183677 | 30 | 1.63704e+06 | 42602.8 | 0.283412 | 0.601765 | 2(Loss) | true |
| Glaze | 2250.27 | 0.072843 | 7992.97ms | 183677 | 1280 | 4.11554e+06 | 77843.2 | 0.0446341 | 1.09987 | 3(Loss) | true |
| simdjson (ondemand) | 1118.31 | 0.148671 | 8369.46ms | 183677 | 80 | 4.33835e+06 | 156636 | 0.120384 | 2.21357 | 4(Loss) | true |
