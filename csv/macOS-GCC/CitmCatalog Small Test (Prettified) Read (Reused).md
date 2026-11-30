
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2253.21 | 0.323124 | 307.274ms | 5839 | 4890 | 311834 | 2471.37 | 0.319404 | 1(Win) | true |
| Jsonifier (two-stage) | 2049.23 | 0.284679 | 334.688ms | 5839 | 4890 | 292628 | 2717.37 | 0.437133 | 2(Loss) | true |
| simdjson (reflection) | 1756.18 | 0.360243 | 383.287ms | 5839 | 1280 | 167009 | 3170.8 | 1.04525 | 3(Loss) | true |
| simdjson (ondemand) | 1645.48 | 0.252013 | 393.067ms | 5839 | 4890 | 355669 | 3384.12 | 0.686102 | 4(Loss) | true |
| Glaze | 1594.1 | 0.352611 | 406.887ms | 5839 | 2560 | 388400 | 3493.2 | 1.21041 | 5(Loss) | true |
