
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2122.05 | 0.270225 | 535.844ms | 11812 | 1280 | 263388 | 5308.45 | 0.276975 | 1.1604 | 1(Win) | true |
| Jsonifier (two-stage) | 1716.65 | 0.162311 | 662.413ms | 11812 | 4890 | 554734 | 6562.07 | 0.191479 | 1.43565 | 2(Loss) | true |
| Glaze | 1547.47 | 0.11933 | 731.379ms | 11812 | 40 | 3018.31 | 7279.5 | 0.204185 | 1.59357 | 3(Loss) | true |
| simdjson (ondemand) | 907.028 | 0.493839 | 1251.17ms | 11812 | 30 | 112849 | 12419.5 | 0.131877 | 2.72319 | 4(Loss) | true |
