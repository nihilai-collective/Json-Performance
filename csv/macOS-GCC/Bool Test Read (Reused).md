
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1878.7 | 3.04894 | 50.2098ms | 905 | 1280 | 251125 | 459.4 | 0.0435161 | 1(Win) | true |
| Glaze | 1527.2 | 1.27764 | 58.3759ms | 905 | 4890 | 254937 | 565.137 | 0.755396 | 2(Loss) | true |
| simdjson (reflection) | 887.572 | 0.693665 | 101.932ms | 905 | 2560 | 116474 | 972.4 | 0.45045 | 3(Loss) | true |
| simdjson (ondemand) | 389.334 | 1.23415 | 240.475ms | 905 | 320 | 239519 | 2216.8 | 1.73759 | 4(Loss) | true |
