
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1411.78 | 0.0414415 | 10033.3ms | 461466 | 320 | 5.34033e+06 | 311727 | 0.0129337 | 2.15274 | 1(Win) | true |
| Jsonifier (two-stage) | 1036.49 | 0.0603441 | 6432.89ms | 461466 | 320 | 2.10071e+07 | 424593 | 0.0420432 | 2.93217 | 2(Loss) | true |
| Glaze | 982.211 | 0.0410201 | 6727.27ms | 461466 | 640 | 2.16194e+07 | 448059 | 0.212584 | 3.09429 | 3(Loss) | true |
| simdjson (ondemand) | 750.676 | 0.0706214 | 8452.07ms | 461466 | 640 | 1.09705e+08 | 586256 | 0.0417014 | 4.04863 | 4(Loss) | true |
