
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1770.26 | 0.679934 | 3650.23ms | 65103 | 80 | 4.5494e+06 | 35072.4 | 1.00422 | 1(Win) | true |
| Glaze | 1702.39 | 0.0631472 | 3774.39ms | 65103 | 2560 | 1.35779e+06 | 36470.6 | 0.0710612 | 2(Loss) | true |
| Jsonifier (two-stage) | 1594.31 | 0.912032 | 4389.97ms | 65103 | 320 | 4.03669e+07 | 38942.8 | 0.215165 | 3(Loss) | true |
| simdjson (ondemand) | 908.547 | 1.22694 | 6739.54ms | 65103 | 160 | 1.12481e+08 | 68336.7 | 1.7088 | 4(Loss) | true |
