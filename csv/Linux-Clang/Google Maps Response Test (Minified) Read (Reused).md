
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2207.08 | 0.0495254 | 571.61ms | 11812 | 80 | 511.162 | 5103.95 | 0.34997 | 1.11584 | 1(Win) | true |
| Jsonifier (two-stage) | 1919.84 | 0.049781 | 624.131ms | 11812 | 80 | 682.551 | 5867.57 | 0.0536561 | 1.28335 | 2(Loss) | true |
| Glaze | 1751.26 | 0.0969736 | 679.46ms | 11812 | 4890 | 190266 | 6432.4 | 0.150527 | 1.40784 | 3(Loss) | true |
| simdjson (ondemand) | 989.421 | 0.415846 | 1237.5ms | 11812 | 160 | 358649 | 11385.2 | 0.288041 | 2.4958 | 4(Loss) | true |
