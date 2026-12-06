
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2182.32 | 0.148423 | 5282.63ms | 728486 | 160 | 3.57215e+07 | 318349 | 0.0351692 | 1(Win) | true |
| Jsonifier (two-stage) | 1879.61 | 0.20581 | 6069.3ms | 728486 | 80 | 4.62946e+07 | 369619 | 1.36551 | 2(Loss) | true |
| Glaze | 1342.33 | 1.27463 | 8243.35ms | 728486 | 40 | 1.7408e+09 | 517562 | 4.97015 | 3(Loss) | true |
| simdjson (ondemand) | 1268.72 | 0.696327 | 9089.64ms | 728486 | 160 | 2.32626e+09 | 547590 | 2.42533 | 4(Loss) | true |
| simdjson (reflection) | 1199.63 | 0.289036 | 8671.6ms | 728486 | 640 | 1.7932e+09 | 579125 | 0.470147 | 5(Loss) | true |
