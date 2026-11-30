
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 490.218 | 0.157744 | 901.337ms | 4604 | 30 | 5988.51 | 8956.67 | 0.111524 | 6.17493 | 1(Win) | true |
| Jsonifier (two-stage) | 441.424 | 0.0936406 | 999.919ms | 4604 | 1280 | 111045 | 9946.72 | 0.0109949 | 6.86925 | 2(Loss) | true |
| Glaze | 284.208 | 0.0724033 | 1546.6ms | 4604 | 4890 | 611818 | 15448.9 | 0.0264998 | 10.6789 | 3(Loss) | true |
| simdjson (ondemand) | 163.12 | 0.0785499 | 2699.41ms | 4604 | 2560 | 1.14443e+06 | 26917.1 | 0.236567 | 18.6069 | 4(Loss) | true |
