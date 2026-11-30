
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1002.24 | 0.199233 | 120.406ms | 1213 | 1280 | 6768.74 | 1154.22 | 0.216129 | 2.97709 | 1(Win) | true |
| Glaze | 346.301 | 0.103005 | 336.994ms | 1213 | 640 | 7577.24 | 3340.47 | 0.0514259 | 8.72721 | 2(Loss) | true |
| simdjson (ondemand) | 299.306 | 0.193208 | 388.23ms | 1213 | 4890 | 272679 | 3864.97 | 0.127726 | 10.103 | 3(Loss) | true |
