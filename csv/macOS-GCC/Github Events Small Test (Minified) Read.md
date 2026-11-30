
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1351.54 | 1.04271 | 132.105ms | 1691 | 1280 | 198137 | 1193.2 | 3.49401 | 1(Win) | true |
| Glaze | 1280.91 | 1.52399 | 126.639ms | 1691 | 1280 | 471223 | 1259 | 2.22119 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1031.38 | 0.671696 | 157.552ms | 1691 | 2560 | 282382 | 1563.6 | 0.736414 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1029.8 | 1.29344 | 146.876ms | 1691 | 640 | 262576 | 1566 | 0.986343 | 3(Tie) | true |
| simdjson (ondemand) | 1010.48 | 0.623536 | 177.743ms | 1691 | 4890 | 484247 | 1595.94 | 2.05936 | 5(Loss) | true |
