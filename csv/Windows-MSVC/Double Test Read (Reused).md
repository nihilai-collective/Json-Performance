
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 817.242 | 0.375088 | 238.256ms | 1811 | 30 | 1885.06 | 2113.33 | 0 | 2.98088 | 1(Win) | true |
| Glaze | 447.002 | 0.0742217 | 390.41ms | 1811 | 320 | 2631.66 | 3863.75 | 0.306402 | 5.48695 | 2(Loss) | true |
| simdjson (ondemand) | 316.157 | 0.269361 | 559.228ms | 1811 | 2560 | 554295 | 5462.81 | 0.0200257 | 7.7894 | 3(Loss) | true |
