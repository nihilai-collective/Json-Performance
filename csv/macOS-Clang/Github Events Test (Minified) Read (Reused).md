
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2267.7 | 0.059165 | 2919.69ms | 53331 | 40 | 7043.31 | 22428.2 | 0.21261 | 1(Win) | true |
| Jsonifier (two-stage) | 1908.85 | 0.609677 | 3304.06ms | 53331 | 320 | 8.44434e+06 | 26644.5 | 2.54589 | 2(Loss) | true |
| Glaze | 1633.55 | 0.214158 | 3554.51ms | 53331 | 4890 | 2.17406e+07 | 31134.9 | 0.733106 | 3(Loss) | true |
| simdjson (ondemand) | 944.483 | 1.31222 | 6541.94ms | 53331 | 30 | 1.49799e+07 | 53850 | 0.0825069 | 4(Loss) | true |
