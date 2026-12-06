
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1079.6 | 0.254348 | 6491.19ms | 461466 | 80 | 8.60009e+07 | 407641 | 0.429592 | 2.29309 | 1(Win) | true |
| Jsonifier (two-stage) | 889.435 | 0.0985676 | 7656.91ms | 461466 | 640 | 1.5223e+08 | 494795 | 0.0847343 | 2.78333 | 2(Loss) | true |
| Glaze | 697.539 | 0.301754 | 9224.45ms | 461466 | 160 | 5.79922e+08 | 630916 | 0.294187 | 3.54909 | 3(Loss) | true |
| simdjson (ondemand) | 521.018 | 0.448247 | 5801.62ms | 461466 | 30 | 4.30061e+08 | 844670 | 0.641865 | 4.75172 | 4(Loss) | true |
