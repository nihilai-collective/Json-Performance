
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1744.49 | 0.0784407 | 7360.44ms | 94653 | 4890 | 8.05606e+06 | 51744.6 | 0.122511 | 1(Win) | true |
| Glaze | 1704.3 | 0.088645 | 7431.61ms | 94653 | 4890 | 1.07794e+07 | 52965 | 0.587093 | 2(Loss) | true |
| Jsonifier (two-stage) | 1596.63 | 0.501576 | 7578.55ms | 94653 | 320 | 2.57327e+07 | 56536.8 | 0.798709 | 3(Loss) | true |
| simdjson (reflection) | 1173.72 | 0.111862 | 5256.85ms | 94653 | 1280 | 9.47368e+06 | 76908 | 0.121331 | 4(Loss) | true |
| simdjson (ondemand) | 1027.57 | 0.198724 | 5356.5ms | 94653 | 320 | 9.75209e+06 | 87846.4 | 0.145921 | 5(Loss) | true |
