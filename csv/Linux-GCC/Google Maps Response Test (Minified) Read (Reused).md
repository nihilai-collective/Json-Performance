
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2218.09 | 0.0619122 | 550.333ms | 11812 | 30 | 296.593 | 5078.6 | 0.507956 | 1.11069 | 1(Win) | true |
| Jsonifier (two-stage) | 2042.66 | 0.169087 | 587.752ms | 11812 | 2560 | 222595 | 5514.77 | 0.34559 | 1.20631 | 2(Loss) | true |
| Glaze | 1871.81 | 0.272149 | 641.8ms | 11812 | 640 | 171679 | 6018.13 | 0.207955 | 1.31709 | 3(Loss) | true |
| simdjson (reflection) | 1543.04 | 0.127512 | 788.136ms | 11812 | 2560 | 221839 | 7300.41 | 0.130382 | 1.59864 | 4(Loss) | true |
| simdjson (ondemand) | 1338.19 | 0.0905066 | 896.527ms | 11812 | 40 | 2321.84 | 8417.95 | 0.155181 | 1.8445 | 5(Loss) | true |
