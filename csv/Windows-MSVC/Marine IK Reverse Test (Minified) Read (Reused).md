
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 793.633 | 0.226012 | 7715.74ms | 1834197 | 160 | 3.97041e+09 | 2.20408e+06 | 0.574502 | 3.8294 | 1(Win) | true |
| Jsonifier (two-stage) | 675.299 | 0.10308 | 8945.33ms | 1834197 | 30 | 2.13879e+08 | 2.5903e+06 | 0.0317752 | 4.50042 | 2(Loss) | true |
| Glaze | 335.34 | 0.0681171 | 8289.29ms | 1834197 | 40 | 5.05003e+08 | 5.21628e+06 | 0.537392 | 9.06355 | 3(Loss) | true |
| simdjson (ondemand) | 213.434 | 0.0946253 | 5957.83ms | 1834197 | 30 | 1.80428e+09 | 8.19565e+06 | 0.365076 | 14.2405 | 4(Loss) | true |
