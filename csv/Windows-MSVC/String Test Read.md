
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 677.258 | 0.254495 | 606.431ms | 4215 | 320 | 73012.4 | 5935.31 | 0.341064 | 4.47141 | 1(Win) | true |
| Glaze | 526.488 | 0.178886 | 719.644ms | 4215 | 40 | 7461.54 | 7635 | 0.065445 | 5.75607 | 2(Loss) | true |
| simdjson (ondemand) | 473.205 | 0.0853565 | 854.567ms | 4215 | 4890 | 257086 | 8494.7 | 0.0604749 | 6.40614 | 3(Loss) | true |
