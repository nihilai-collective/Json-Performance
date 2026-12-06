
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 748.688 | 0.0889756 | 8451.43ms | 1834197 | 40 | 1.72859e+08 | 2.33639e+06 | 0.272492 | 1(Win) | true |
| Jsonifier (two-stage) | 696.285 | 0.0681167 | 8896.78ms | 1834197 | 80 | 2.34269e+08 | 2.51223e+06 | 0.0353392 | 2(Loss) | true |
| Glaze | 538.743 | 0.149574 | 5470.12ms | 1834197 | 40 | 9.43414e+08 | 3.24687e+06 | 0.0524619 | 3(Loss) | true |
| simdjson (ondemand) | 464.387 | 0.216641 | 6195.71ms | 1834197 | 80 | 5.32728e+09 | 3.76675e+06 | 0.459347 | 4(Loss) | true |
