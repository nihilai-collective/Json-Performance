
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1065.19 | 0.186066 | 131.778ms | 1313 | 80 | 382.733 | 1175.54 | 0.213276 | 1(Win) | true |
| Glaze | 617.855 | 0.358132 | 199.646ms | 1313 | 1280 | 67430.1 | 2026.65 | 0.462901 | 2(Loss) | true |
| simdjson (ondemand) | 283.159 | 0.108315 | 459.112ms | 1313 | 30 | 688.282 | 4422.17 | 0.127978 | 3(Loss) | true |
