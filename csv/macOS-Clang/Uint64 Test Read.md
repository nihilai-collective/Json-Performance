
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1103.5 | 0.0887461 | 108.398ms | 1213 | 320 | 276.967 | 1048.31 | 0.0134163 | 1(Win) | true |
| Glaze | 655.258 | 0.0636385 | 180.741ms | 1213 | 640 | 807.825 | 1765.42 | 0.173595 | 2(Loss) | true |
| simdjson (ondemand) | 274.544 | 0.0417594 | 499.164ms | 1213 | 160 | 495.367 | 4213.56 | 0.113492 | 3(Loss) | true |
