
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 608.335 | 0.309523 | 147.681ms | 905 | 80 | 1542.72 | 1418.75 | 0.0880282 | 3.98493 | 1(Win) | true |
| Glaze | 508.439 | 0.147275 | 176.339ms | 905 | 40 | 250 | 1697.5 | 0.147059 | 4.77895 | 2(Loss) | true |
| simdjson (ondemand) | 162.742 | 0.14247 | 558.588ms | 905 | 30 | 1712.64 | 5303.33 | 0.0628931 | 15.0933 | 3(Loss) | true |
