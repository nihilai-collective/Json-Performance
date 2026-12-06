
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25829.4 | 0.177478 | 1727.75ms | 466906 | 1280 | 1.1982e+06 | 17239.1 | 0.0652387 | 0.0956932 | 1(Win) | true |
| simdjson (ondemand) | 17762.9 | 0.015269 | 2482.66ms | 466906 | 30 | 439.513 | 25067.7 | 0.0810478 | 0.139233 | 2(Loss) | true |
| Glaze | 2683.41 | 0.130648 | 8665.34ms | 466906 | 160 | 7.51987e+06 | 165937 | 0.00932498 | 0.92248 | 3(Loss) | true |
