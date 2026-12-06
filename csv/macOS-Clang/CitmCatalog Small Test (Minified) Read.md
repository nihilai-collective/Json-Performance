
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1253.98 | 0.0234417 | 250.432ms | 3223 | 1280 | 422.596 | 2451.14 | 0.0214551 | 1(Win) | true |
| Jsonifier (two-stage) | 1027.01 | 0.0867287 | 305.443ms | 3223 | 4890 | 32946.5 | 2992.87 | 0.0913504 | 2(Loss) | true |
| Glaze | 874.17 | 0.0897135 | 358.566ms | 3223 | 320 | 3184.16 | 3516.13 | 0.125956 | 3(Loss) | true |
| simdjson (ondemand) | 602.755 | 0.544327 | 495.44ms | 3223 | 640 | 493105 | 5099.41 | 0.228761 | 4(Loss) | true |
