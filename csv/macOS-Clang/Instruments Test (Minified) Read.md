
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2214.61 | 1.42714 | 4569.22ms | 108313 | 80 | 3.5448e+07 | 46642.7 | 0.300195 | 1(Win) | true |
| Jsonifier (two-stage) | 1553.12 | 0.288664 | 6899.09ms | 108313 | 1280 | 4.71791e+07 | 66508.5 | 0.177835 | 2(Loss) | true |
| Glaze | 1333.27 | 0.569064 | 8041.67ms | 108313 | 640 | 1.24402e+08 | 77475.2 | 0.902982 | 3(Loss) | true |
| simdjson (ondemand) | 601.692 | 0.19465 | 8652.72ms | 108313 | 1280 | 1.42932e+08 | 171675 | 0.679778 | 4(Loss) | true |
