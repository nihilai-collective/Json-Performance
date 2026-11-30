
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1803.8 | 0.0803908 | 313.706ms | 5839 | 80 | 492.724 | 3087.1 | 0.148785 | 1(Win) | true |
| Jsonifier (two-stage) | 1587.71 | 0.504679 | 368.881ms | 5839 | 40 | 12532.1 | 3507.25 | 1.12983 | 2(Loss) | true |
| Glaze | 1294.91 | 0.077372 | 439.576ms | 5839 | 160 | 1771.27 | 4300.29 | 0.0306759 | 3(Loss) | true |
| simdjson (ondemand) | 1183.23 | 0.106479 | 474.414ms | 5839 | 2560 | 64284.6 | 4706.21 | 0.0878685 | 4(Loss) | true |
