
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1190.13 | 0.189448 | 957.557ms | 11812 | 4890 | 1.57236e+06 | 9465.21 | 0.829951 | 2.07315 | 1(Win) | true |
| Jsonifier (two-stage) | 1030.95 | 0.227726 | 1140.87ms | 11812 | 30 | 18574.7 | 10926.7 | 0.0914355 | 2.39001 | 2(Loss) | true |
| Glaze | 739.403 | 0.144017 | 1593.88ms | 11812 | 40 | 19256.4 | 15235 | 0.576463 | 3.34047 | 3(Loss) | true |
| simdjson (ondemand) | 534.067 | 0.154083 | 2173.81ms | 11812 | 40 | 42250 | 21092.5 | 0.256148 | 4.63023 | 4(Loss) | true |
