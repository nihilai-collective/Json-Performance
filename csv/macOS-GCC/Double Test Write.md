
----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 323.959 | 0.231897 | 597.349ms | 1997 | 4890 | 908813 | 5878.79 | 0.748154 | 1(Win) | true |
| simdjson (reflection) | 315.239 | 0.471105 | 612.731ms | 1997 | 1280 | 1.03686e+06 | 6041.4 | 0.109127 | 2(Loss) | true |
| Glaze | 200.579 | 1.37123 | 913.754ms | 1798 | 160 | 2.19863e+06 | 8548.8 | 0.093668 | 3(Loss) | true |
