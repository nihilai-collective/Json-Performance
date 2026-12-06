
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1665.41 | 0.339862 | 8066.26ms | 466906 | 80 | 6.60559e+07 | 267368 | 0.13014 | 1.48638 | 1(Win) | true |
| Jsonifier (two-stage) | 1328.66 | 0.166258 | 9873.45ms | 466906 | 320 | 9.93454e+07 | 335132 | 0.228491 | 1.86312 | 2(Loss) | true |
| Glaze | 1287.12 | 0.179531 | 5016.2ms | 466906 | 320 | 1.23438e+08 | 345948 | 0.57846 | 1.9233 | 3(Loss) | true |
| simdjson (ondemand) | 1117.71 | 0.43295 | 5501.85ms | 466906 | 40 | 1.18997e+08 | 398382 | 0.346552 | 2.21486 | 4(Loss) | true |
