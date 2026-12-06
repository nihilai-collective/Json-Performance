
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1184.64 | 0.028443 | 375.488ms | 4215 | 640 | 596.149 | 3393.22 | 0.134416 | 1(Win) | true |
| Glaze | 797.746 | 0.136732 | 482.954ms | 4215 | 30 | 1424.05 | 5038.87 | 0.11126 | 2(Loss) | true |
| simdjson (ondemand) | 697.134 | 0.0990433 | 593.222ms | 4215 | 80 | 2609.17 | 5766.09 | 0.0483196 | 3(Loss) | true |
