
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1012.74 | 0.388528 | 6731ms | 461466 | 40 | 1.14022e+08 | 434552 | 0.0569227 | 2.4445 | 1(Win) | true |
| Jsonifier (two-stage) | 791.49 | 0.337997 | 8369.93ms | 461466 | 40 | 1.41278e+08 | 556025 | 0.110729 | 3.12782 | 2(Loss) | true |
| Glaze | 734.828 | 0.111567 | 9126.2ms | 461466 | 640 | 2.85733e+08 | 598900 | 1.12234 | 3.36904 | 3(Loss) | true |
| simdjson (ondemand) | 578.085 | 0.201782 | 5513.77ms | 461466 | 80 | 1.88777e+08 | 761286 | 0.0652282 | 4.28261 | 4(Loss) | true |
