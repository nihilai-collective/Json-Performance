
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2129.65 | 0.0537869 | 213.934ms | 4857 | 160 | 218.975 | 2175.01 | 0.0744805 | 1.14788 | 1(Win) | true |
| Jsonifier (two-stage) | 1900.44 | 0.169317 | 252.161ms | 4857 | 30 | 510.92 | 2437.33 | 0.0273448 | 1.28918 | 2(Loss) | true |
| simdjson (reflection) | 1679.46 | 0.0889489 | 284.573ms | 4857 | 80 | 481.468 | 2758.03 | 0.301839 | 1.46038 | 3(Loss) | true |
| Glaze | 1619.38 | 0.102085 | 289.411ms | 4857 | 40 | 341.054 | 2860.35 | 0.00990457 | 1.5141 | 4(Loss) | true |
| simdjson (ondemand) | 1284.69 | 0.278014 | 362.261ms | 4857 | 1280 | 128613 | 3605.55 | 0.167041 | 1.9128 | 5(Loss) | true |
