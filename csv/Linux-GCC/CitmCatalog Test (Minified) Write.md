
----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11168.3 | 0.0617155 | 4309.76ms | 500299 | 4890 | 3.39925e+06 | 42721.1 | 0.0942302 | 0.22154 | 1(Win) | true |
| simdjson (reflection) | 9947.49 | 0.0556664 | 4816.71ms | 500299 | 4890 | 3.486e+06 | 47964.1 | 0.00872794 | 0.24874 | 2(Loss) | true |
| Glaze | 4126.88 | 0.221934 | 6092.03ms | 500299 | 80 | 5.26689e+06 | 115613 | 0.0458646 | 0.599751 | 3(Loss) | true |
