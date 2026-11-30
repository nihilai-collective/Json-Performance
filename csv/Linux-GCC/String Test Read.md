
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2217.09 | 0.0429624 | 186.023ms | 4215 | 30 | 18.2023 | 1813.07 | 0.0183817 | 1.09978 | 1(Win) | true |
| simdjson (stage-1) | 2211.52 | 0.0403438 | 187.858ms | 4215 | 80 | 43.0188 | 1817.64 | 0.0240755 | 1.10305 | 2(Loss) | true |
