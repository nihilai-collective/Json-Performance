
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 594.464 | 1.1866 | 5041.28ms | 1834197 | 30 | 3.65737e+10 | 2.94252e+06 | 1.69383 | 1(Win) | true |
| Jsonifier (two-stage) | 548.205 | 0.959008 | 5393.21ms | 1834197 | 40 | 3.74551e+10 | 3.19083e+06 | 2.05362 | 2(Loss) | true |
| Glaze | 401.718 | 0.770526 | 7064.98ms | 1834197 | 30 | 3.37711e+10 | 4.35436e+06 | 0.734579 | 3(Loss) | true |
| simdjson (ondemand) | 357.785 | 0.856149 | 8069.97ms | 1834197 | 80 | 1.40164e+11 | 4.88904e+06 | 3.07997 | 4(Loss) | true |
