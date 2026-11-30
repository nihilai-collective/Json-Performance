
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 650.601 | 1.02973 | 9338.51ms | 1834197 | 40 | 3.06597e+10 | 2.68863e+06 | 2.87623 | 1(Win) | true |
| Jsonifier (two-stage) | 606.074 | 0.617137 | 5032.66ms | 1834197 | 80 | 2.53802e+10 | 2.88616e+06 | 1.36886 | 2(Loss) | true |
| Glaze | 449.465 | 0.927126 | 6397.03ms | 1834197 | 80 | 1.04152e+11 | 3.89179e+06 | 0.227329 | 3(Loss) | true |
| simdjson (ondemand) | 388.349 | 0.904125 | 7544.46ms | 1834197 | 30 | 4.97539e+10 | 4.50427e+06 | 0.691223 | 4(Loss) | true |
