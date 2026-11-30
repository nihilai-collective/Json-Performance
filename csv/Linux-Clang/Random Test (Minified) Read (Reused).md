
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1986.37 | 0.142969 | 7588.06ms | 461466 | 320 | 3.21066e+07 | 221554 | 0.690773 | 1.24622 | 1(Win) | true |
| Jsonifier (two-stage) | 1534.68 | 0.183756 | 9288.48ms | 461466 | 160 | 4.44269e+07 | 286761 | 0.316545 | 1.61301 | 2(Loss) | true |
| Glaze | 1268.74 | 0.137227 | 5333.81ms | 461466 | 640 | 1.45008e+08 | 346870 | 0.04063 | 1.95119 | 3(Loss) | true |
| simdjson (ondemand) | 912.395 | 0.372278 | 6942.79ms | 461466 | 30 | 9.67316e+07 | 482344 | 0.0190979 | 2.7133 | 4(Loss) | true |
