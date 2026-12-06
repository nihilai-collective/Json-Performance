
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 790.054 | 0.0719244 | 579.979ms | 4604 | 80 | 1278.2 | 5557.49 | 0.152937 | 3.11936 | 1(Win) | true |
| Jsonifier (two-stage) | 697.349 | 0.148687 | 627.611ms | 4604 | 2560 | 224365 | 6296.3 | 0.0711903 | 3.53421 | 2(Loss) | true |
| Glaze | 641.418 | 0.35933 | 681.623ms | 4604 | 320 | 193609 | 6845.32 | 0.63112 | 3.84414 | 3(Loss) | true |
| simdjson (ondemand) | 546.767 | 0.106962 | 815.666ms | 4604 | 4890 | 360770 | 8030.33 | 0.17576 | 4.51366 | 4(Loss) | true |
