
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1332.23 | 0.850689 | 8247.58ms | 466906 | 320 | 2.587e+09 | 334235 | 1.03362 | 1.85805 | 1(Win) | true |
| Jsonifier (two-stage) | 1061.71 | 1.41236 | 5162.13ms | 466906 | 80 | 2.80687e+09 | 419394 | 0.481872 | 2.33166 | 2(Loss) | true |
| Glaze | 1026.7 | 0.920536 | 5552.51ms | 466906 | 160 | 2.5502e+09 | 433697 | 0.511454 | 2.4111 | 3(Loss) | true |
| simdjson (ondemand) | 950.11 | 0.797661 | 5716.84ms | 466906 | 160 | 2.23598e+09 | 468658 | 0.503947 | 2.60557 | 4(Loss) | true |
