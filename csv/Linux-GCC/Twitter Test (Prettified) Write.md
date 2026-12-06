
----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17169.1 | 0.197668 | 3934.52ms | 716365 | 640 | 3.95936e+06 | 39791.1 | 0.0388821 | 0.144101 | 1(Win) | true |
| Glaze | 4667.48 | 0.0769212 | 7686.27ms | 716365 | 640 | 8.1129e+06 | 146370 | 0.0468499 | 0.5303 | 2(Loss) | true |
| simdjson (reflection) | 598.196 | 0.0629017 | 7148.58ms | 716365 | 80 | 4.12854e+07 | 1.14207e+06 | 0.616128 | 4.13865 | 3(Loss) | true |
