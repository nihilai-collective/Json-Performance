
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1322.4 | 0.105539 | 8787.41ms | 461466 | 640 | 7.89514e+07 | 332795 | 0.182211 | 1.87197 | 1(Win) | true |
| Jsonifier (two-stage) | 1144.41 | 0.21026 | 5028.28ms | 461466 | 640 | 4.18416e+08 | 384554 | 0.349834 | 2.16315 | 2(Loss) | true |
| simdjson (reflection) | 1032.61 | 0.199881 | 5469.44ms | 461466 | 160 | 1.16111e+08 | 426192 | 0.206835 | 2.3974 | 3(Loss) | true |
| simdjson (ondemand) | 1010.56 | 0.134422 | 5598.27ms | 461466 | 160 | 5.48298e+07 | 435489 | 0.169819 | 2.44966 | 4(Loss) | true |
| Glaze | 985.363 | 0.11114 | 5831.98ms | 461466 | 320 | 7.88458e+07 | 446626 | 0.750732 | 2.51235 | 5(Loss) | true |
