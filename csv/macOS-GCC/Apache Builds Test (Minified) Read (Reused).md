
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1920.18 | 1.36659 | 7687.08ms | 94653 | 30 | 1.23817e+07 | 47010.1 | 2.13182 | 1(Win) | true |
| Glaze | 1651.23 | 0.487212 | 7641.57ms | 94653 | 160 | 1.13504e+07 | 54667.2 | 0.306373 | 2(Loss) | true |
| Jsonifier (two-stage) | 1568.42 | 0.113393 | 8042.52ms | 94653 | 4890 | 2.0827e+07 | 57553.7 | 0.955842 | 3(Loss) | true |
| simdjson (reflection) | 1037.21 | 0.17918 | 5541.24ms | 94653 | 2560 | 6.22522e+07 | 87029.6 | 0.365807 | 4(Loss) | true |
| simdjson (ondemand) | 1014 | 0.228567 | 5664.98ms | 94653 | 1280 | 5.29946e+07 | 89022 | 0.260379 | 5(Loss) | true |
