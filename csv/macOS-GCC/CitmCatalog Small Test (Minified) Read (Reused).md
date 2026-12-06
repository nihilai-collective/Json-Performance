
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1964.87 | 0.46679 | 213.369ms | 3223 | 4890 | 260738 | 1564.32 | 0.633787 | 1(Win) | true |
| Jsonifier (two-stage) | 1435.77 | 0.50501 | 272.542ms | 3223 | 1280 | 149611 | 2140.8 | 0.0560224 | 2(Loss) | true |
| Glaze | 1268.39 | 0.428 | 300.25ms | 3223 | 2560 | 275385 | 2423.3 | 0.119815 | 3(Loss) | true |
| simdjson (reflection) | 1128.82 | 0.265264 | 328.631ms | 3223 | 4890 | 255113 | 2722.92 | 0.0837146 | 4(Loss) | true |
| simdjson (ondemand) | 1090.05 | 0.23708 | 334.093ms | 3223 | 4890 | 218537 | 2819.77 | 0.18869 | 5(Loss) | true |
