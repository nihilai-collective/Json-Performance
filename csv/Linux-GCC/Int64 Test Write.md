
----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1614.82 | 0.101364 | 78.7758ms | 1313 | 40 | 24.7122 | 775.425 | 0.0955551 | 1.48357 | 1(Win) | true |
| simdjson (reflection) | 385.11 | 0.236721 | 330.79ms | 1313 | 1280 | 75830.1 | 3251.47 | 0.124714 | 6.37879 | 2(Loss) | true |
| Glaze | 329.121 | 0.0424477 | 386.289ms | 1313 | 160 | 417.298 | 3804.6 | 0.155316 | 7.47299 | 3(Loss) | true |
