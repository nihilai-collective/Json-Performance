
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1355.04 | 0.541705 | 943.328ms | 11812 | 640 | 1.29793e+06 | 8313.28 | 0.163252 | 1.81972 | 1(Win) | true |
| Jsonifier (two-stage) | 1102.97 | 0.277635 | 1134.23ms | 11812 | 4890 | 3.93164e+06 | 10213.1 | 0.0361854 | 2.23775 | 2(Loss) | true |
| Glaze | 812.848 | 0.190258 | 1507.18ms | 11812 | 2560 | 1.77973e+06 | 13858.4 | 0.153663 | 3.03906 | 3(Loss) | true |
| simdjson (ondemand) | 606.495 | 0.342007 | 2006.12ms | 11812 | 640 | 2.58251e+06 | 18573.6 | 0.186262 | 4.07568 | 4(Loss) | true |
