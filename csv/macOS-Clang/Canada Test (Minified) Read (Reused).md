
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 905.425 | 0.143816 | 9059.42ms | 2251027 | 160 | 1.86032e+09 | 2.37098e+06 | 0.163634 | 1(Win) | true |
| Jsonifier (two-stage) | 790.914 | 0.082554 | 10210.6ms | 2251027 | 30 | 1.50626e+08 | 2.71426e+06 | 0.363415 | 2(Loss) | true |
| Glaze | 702.185 | 0.0658364 | 5483.73ms | 2251027 | 40 | 1.62051e+08 | 3.05724e+06 | 0.101342 | 3(Loss) | true |
| simdjson (ondemand) | 618.436 | 0.0784527 | 6109.58ms | 2251027 | 30 | 2.22489e+08 | 3.47125e+06 | 0.0270917 | 4(Loss) | true |
