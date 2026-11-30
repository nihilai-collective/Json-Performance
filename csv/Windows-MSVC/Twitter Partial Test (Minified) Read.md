
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7525.44 | 0.0817248 | 6044.59ms | 466906 | 4890 | 1.14344e+07 | 59169.4 | 0.669118 | 0.328788 | 1(Win) | true |
| Jsonifier (two-stage) | 7158.69 | 0.0949649 | 6213.18ms | 466906 | 4890 | 1.70619e+07 | 62200.8 | 0.450257 | 0.345622 | 2(Loss) | true |
| simdjson (ondemand) | 3177.95 | 0.107608 | 7218.18ms | 466906 | 1280 | 2.90981e+07 | 140114 | 0.00334537 | 0.77882 | 3(Loss) | true |
| Glaze | 2610.69 | 0.0907451 | 8746.77ms | 466906 | 1280 | 3.06624e+07 | 170559 | 0.140379 | 0.948116 | 4(Loss) | true |
