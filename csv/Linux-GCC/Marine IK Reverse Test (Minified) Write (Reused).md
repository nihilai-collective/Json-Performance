
----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1687.61 | 0.137471 | 6996.93ms | 1922245 | 40 | 8.91973e+07 | 1.08626e+06 | 0.0456241 | 1.46697 | 1(Win) | true |
| simdjson (reflection) | 1018.87 | 0.0840363 | 5625.31ms | 1922245 | 80 | 1.82897e+08 | 1.79925e+06 | 0.0227869 | 2.4299 | 2(Loss) | true |
| Glaze | 895.708 | 0.157519 | 6352.3ms | 1833577 | 30 | 2.83695e+08 | 1.95224e+06 | 0.0652261 | 2.76408 | 3(Loss) | true |
