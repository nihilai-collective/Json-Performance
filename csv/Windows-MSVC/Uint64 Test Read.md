
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 836.481 | 0.282537 | 141.35ms | 1213 | 4890 | 74656.9 | 1382.94 | 0.0158533 | 2.90236 | 1(Win) | true |
| Glaze | 350.813 | 0.0930497 | 341.412ms | 1213 | 80 | 753.165 | 3297.5 | 0.0758725 | 6.95972 | 2(Loss) | true |
| simdjson (ondemand) | 268.458 | 0.172182 | 435.084ms | 1213 | 4890 | 269187 | 4309.08 | 0.00130696 | 9.16636 | 3(Loss) | true |
