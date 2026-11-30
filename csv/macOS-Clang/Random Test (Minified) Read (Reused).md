
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1530.87 | 1.86617 | 8903.71ms | 461466 | 30 | 8.63427e+08 | 287475 | 0.766782 | 1(Win) | true |
| Jsonifier (two-stage) | 1231.98 | 0.393398 | 6164.39ms | 461466 | 40 | 7.89948e+07 | 357221 | 1.29368 | 2(Loss) | true |
| Glaze | 961.714 | 1.11022 | 7694.62ms | 461466 | 30 | 7.74325e+08 | 457608 | 2.77413 | 3(Loss) | true |
| simdjson (ondemand) | 666.682 | 0.462237 | 9798.27ms | 461466 | 320 | 2.97935e+09 | 660117 | 3.39713 | 4(Loss) | true |
