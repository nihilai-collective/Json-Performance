
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1974.37 | 0.21187 | 153.911ms | 2632 | 1280 | 9286.74 | 1271.33 | 0.0429975 | 1.50995 | 1(Win) | true |
| Glaze | 1819.36 | 0.144869 | 164.738ms | 2632 | 2560 | 10226.5 | 1379.65 | 0.258317 | 1.64673 | 2(Loss) | true |
| Jsonifier (two-stage) | 1595.67 | 0.207011 | 185.873ms | 2632 | 1280 | 13573.2 | 1573.05 | 0.194068 | 1.8832 | 3(Loss) | true |
| simdjson (ondemand) | 1175.12 | 0.110808 | 245.706ms | 2632 | 2560 | 14341.3 | 2136.02 | 0.190553 | 2.55629 | 4(Loss) | true |
