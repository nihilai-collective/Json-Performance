
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 664.243 | 0.102363 | 132.87ms | 905 | 2560 | 4528.67 | 1299.34 | 0.0811054 | 4.51003 | 1(Win) | true |
| Glaze | 642.214 | 0.430429 | 136.468ms | 905 | 4890 | 163625 | 1343.91 | 0.440813 | 4.67342 | 2(Loss) | true |
| simdjson (ondemand) | 176.86 | 0.131253 | 490.865ms | 905 | 40 | 1641.03 | 4880 | 0 | 17.1385 | 3(Loss) | true |
