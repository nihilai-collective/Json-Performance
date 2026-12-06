
----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 333.419 | 0.941979 | 645.998ms | 1997 | 80 | 231605 | 5712 | 0.27933 | 1(Win) | true |
| Jsonifier | 311.884 | 0.524392 | 582.716ms | 1997 | 1280 | 1.31248e+06 | 6106.4 | 3.23235 | 2(Loss) | true |
| Glaze | 203.816 | 0.281895 | 890.822ms | 1798 | 2560 | 1.43985e+06 | 8413 | 0.552182 | 3(Loss) | true |
