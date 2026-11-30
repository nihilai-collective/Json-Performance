
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 687.135 | 0.229013 | 596.632ms | 4215 | 40 | 7179.49 | 5850 | 0.11383 | 3.58229 | 1(Win) | true |
| Glaze | 547.835 | 0.116376 | 705.912ms | 4215 | 40 | 2916.67 | 7337.5 | 0.170068 | 4.50044 | 2(Loss) | true |
| simdjson (ondemand) | 418.297 | 0.133479 | 966.534ms | 4215 | 4890 | 804564 | 9609.78 | 0.0478445 | 5.89456 | 3(Loss) | true |
