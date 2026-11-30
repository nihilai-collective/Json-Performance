
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2169.66 | 0.317346 | 198.72ms | 4390 | 2560 | 95995.7 | 1929.63 | 0.27595 | 1.12437 | 1(Win) | true |
| Jsonifier (two-stage) | 1676.17 | 0.485145 | 253.212ms | 4390 | 640 | 93976.1 | 2497.74 | 0.0659155 | 1.45997 | 2(Loss) | true |
| Glaze | 1568.02 | 0.359722 | 273.304ms | 4390 | 1280 | 118079 | 2670.01 | 0.0613209 | 1.56266 | 3(Loss) | true |
| simdjson (ondemand) | 967.319 | 0.101165 | 437.378ms | 4390 | 80 | 1533.69 | 4328.07 | 0.0109737 | 2.5432 | 4(Loss) | true |
