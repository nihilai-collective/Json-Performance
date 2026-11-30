
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2621.79 | 0.0915061 | 126.347ms | 3370 | 160 | 201.319 | 1225.84 | 0.0326201 | 0.923568 | 1(Win) | true |
| Jsonifier (two-stage) | 2488.6 | 0.0497451 | 219.592ms | 3370 | 160 | 66.0346 | 1291.44 | 0.0043554 | 0.973999 | 2(Loss) | true |
| simdjson (reflection) | 2225.95 | 0.122249 | 147.706ms | 3370 | 80 | 249.235 | 1443.83 | 0.234302 | 1.09098 | 3(Loss) | true |
| Glaze STATISTICAL TIE | 2110.67 | 0.0404997 | 156.03ms | 3370 | 160 | 60.8474 | 1522.68 | 0.0727043 | 1.15185 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 2107.9 | 0.149842 | 225.677ms | 3370 | 80 | 417.559 | 1524.69 | 0.00901743 | 1.15328 | 4(Tie) | true |
