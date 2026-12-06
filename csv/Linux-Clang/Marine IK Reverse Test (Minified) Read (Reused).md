
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 466.07 | 0.13429 | 5967.87ms | 1834197 | 40 | 1.0161e+09 | 3.75314e+06 | 0.179967 | 10.8272 | 53.0972 | 11.4125 | 0.040437 | 0.314254 | 0.000386109 | 1(Win) | true |
| simdjson (ondemand) | 293.468 | 0.0787621 | 9327.87ms | 1834197 | 80 | 1.76317e+09 | 5.96053e+06 | 0.0526674 | 17.3909 | 97.5858 | 19.5778 | 0.0421725 | 0.768 | 0.00633007 | 2(Loss) | true |
