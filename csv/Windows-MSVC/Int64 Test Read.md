
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 927.466 | 0.334334 | 138.607ms | 1313 | 4890 | 99632.8 | 1350.1 | 0.22339 | 2.61623 | 1(Win) | true |
| Glaze | 370.41 | 0.277335 | 341.515ms | 1313 | 2560 | 225017 | 3380.51 | 0.17247 | 6.59807 | 2(Loss) | true |
| simdjson (ondemand) | 293.938 | 0.129385 | 433.892ms | 1313 | 80 | 2430.38 | 4260 | 0.117509 | 8.35773 | 3(Loss) | true |
