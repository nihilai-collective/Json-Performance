
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1023.21 | 0.290825 | 117.191ms | 1213 | 30 | 324.323 | 1130.57 | 0.245315 | 1(Win) | true |
| Glaze | 586.466 | 0.462996 | 199.391ms | 1213 | 1280 | 106758 | 1972.5 | 2.11548 | 2(Loss) | true |
| simdjson (ondemand) | 253.03 | 0.0979883 | 476.735ms | 1213 | 40 | 802.763 | 4571.82 | 0.0216955 | 3(Loss) | true |
