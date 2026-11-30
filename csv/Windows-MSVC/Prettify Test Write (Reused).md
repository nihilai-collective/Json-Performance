
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4282.71 | 0.380115 | 8242.61ms | 699405 | 80 | 2.80377e+07 | 155744 | 0.187356 | 0.57801 | 1(Win) | true |
| Glaze | 2883.42 | 0.341295 | 6109.33ms | 699405 | 160 | 9.97287e+07 | 231324 | 0.0691193 | 0.858518 | 2(Loss) | true |
| simdjson (ondemand) | 1344.12 | 0.237266 | 7228.89ms | 767297 | 160 | 2.6696e+08 | 544411 | 0.0505388 | 1.8414 | 3(Loss) | true |
