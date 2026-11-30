
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1134.63 | 0.801452 | 113.156ms | 1313 | 1280 | 100136 | 1103.6 | 0.433057 | 1(Win) | true |
| Glaze | 805.553 | 0.607003 | 160.088ms | 1313 | 4890 | 435343 | 1554.43 | 2.79966 | 2(Loss) | true |
| simdjson (reflection) | 566.373 | 0.368399 | 237.02ms | 1313 | 4890 | 324393 | 2210.87 | 1.18381 | 3(Loss) | true |
| simdjson (ondemand) | 256.598 | 0.48309 | 513.999ms | 1313 | 2560 | 1.42272e+06 | 4879.9 | 3.06889 | 4(Loss) | true |
