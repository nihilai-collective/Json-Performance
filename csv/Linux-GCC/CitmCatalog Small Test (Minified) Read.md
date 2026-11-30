
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1906.65 | 0.0711142 | 881.227ms | 3223 | 320 | 420.574 | 1612.09 | 0.0596693 | 2.76927 | 10.6509 | 1.98449 | 0.00110728 | 3.5875e-05 | 6.78715e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 1441.21 | 0.0493821 | 934.588ms | 3223 | 4890 | 5423.92 | 2132.71 | 0.0737493 | 3.61253 | 14.0894 | 2.44276 | 0.00138365 | 6.87162e-05 | 3.07732e-05 | 2(Loss) | true |
| Glaze | 1352.65 | 0.107237 | 943.888ms | 3223 | 2560 | 15201.2 | 2272.35 | 0.0115506 | 3.8629 | 14.6196 | 2.83339 | 0.00224667 | 0.000106413 | 5.28428e-05 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1248.87 | 0.14484 | 969.1ms | 3223 | 40 | 508.302 | 2461.18 | 0.182168 | 4.18966 | 15.6596 | 2.73937 | 0.00173751 | 6.2054e-05 | 1.55135e-05 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1247.28 | 0.0467466 | 967.681ms | 3223 | 4890 | 6489.31 | 2464.31 | 0.241862 | 4.1605 | 15.2231 | 2.6041 | 0.00157552 | 0.000133308 | 5.71683e-05 | 4(Tie) | true |
