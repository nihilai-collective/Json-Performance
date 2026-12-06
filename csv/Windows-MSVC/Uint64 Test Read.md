
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 713.803 | 0.226221 | 170.294ms | 1213 | 160 | 2150.55 | 1620.62 | 0.11583 | 3.38812 | 1(Win) | true |
| Glaze | 293.967 | 0.479975 | 396.54ms | 1213 | 1280 | 456636 | 3935.16 | 0.0079406 | 8.31459 | 2(Loss) | true |
| simdjson (ondemand) | 228.644 | 0.285623 | 508.575ms | 1213 | 2560 | 534597 | 5059.41 | 0.315225 | 10.7604 | 3(Loss) | true |
