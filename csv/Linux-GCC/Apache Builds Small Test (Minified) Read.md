
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2707.78 | 0.044124 | 95.6405ms | 2632 | 640 | 107.072 | 926.986 | 0.137901 | 0.888784 | 1(Win) | true |
| Jsonifier (two-stage) | 2485.1 | 0.0841094 | 104.828ms | 2632 | 40 | 28.8692 | 1010.05 | 0.00824974 | 0.969054 | 2(Loss) | true |
| simdjson (reflection) | 1948.89 | 0.127184 | 132.219ms | 2632 | 40 | 107.331 | 1287.95 | 0.133465 | 1.24269 | 3(Loss) | true |
| simdjson (ondemand) | 1812.35 | 0.123273 | 142.292ms | 2632 | 160 | 466.383 | 1384.98 | 0.0808426 | 1.34014 | 4(Loss) | true |
| Glaze | 1622.54 | 0.393869 | 157.674ms | 2632 | 30 | 1113.79 | 1547 | 0.278732 | 1.50081 | 5(Loss) | true |
