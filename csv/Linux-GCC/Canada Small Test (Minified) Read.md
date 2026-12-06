
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 960.836 | 0.341061 | 471.031ms | 4630 | 320 | 78609.7 | 4595.49 | 0.0658688 | 2.56208 | 1(Win) | true |
| Jsonifier (two-stage) | 823.122 | 0.0537538 | 545.284ms | 4630 | 40 | 332.592 | 5364.35 | 0.311275 | 2.99266 | 2(Loss) | true |
| Glaze | 771.717 | 0.184183 | 576.346ms | 4630 | 2560 | 284305 | 5721.67 | 0.0942209 | 3.19371 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 710.804 | 0.0664853 | 638.178ms | 4630 | 30 | 511.724 | 6212 | 0.1607 | 3.46852 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 710.21 | 0.105352 | 624.757ms | 4630 | 4890 | 209790 | 6217.19 | 0.0599058 | 3.47103 | 4(Tie) | true |
