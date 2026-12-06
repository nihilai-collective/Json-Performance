
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3433.47 | 0.0616461 | 716.071ms | 25388 | 40 | 755.897 | 7051.73 | 0.038658 | 0.718305 | 1(Win) | true |
| Jsonifier | 3299.1 | 0.105545 | 746.509ms | 25388 | 4890 | 293394 | 7338.93 | 0.0234061 | 0.747828 | 2(Loss) | true |
| Glaze | 2483.54 | 0.0637721 | 1034.37ms | 25388 | 40 | 1546.1 | 9748.95 | 0.0703134 | 0.99445 | 3(Loss) | true |
| simdjson (ondemand) | 1968.9 | 0.0753173 | 1234.56ms | 25388 | 4890 | 419476 | 12297.1 | 0.449997 | 1.25475 | 4(Loss) | true |
