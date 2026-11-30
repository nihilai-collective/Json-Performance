
----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4444.95 | 0.0787719 | 5113.94ms | 1834197 | 320 | 3.07504e+07 | 393532 | 0.192502 | 1.14179 | 5.7693 | 0.914888 | 0.0060712 | 0.0754559 | 3.15704e-06 | 1(Win) | true |
| simdjson (ondemand) | 4330.52 | 0.0786986 | 5254.69ms | 1834197 | 80 | 8.08419e+06 | 403930 | 0.107687 | 1.17017 | 6.52899 | 0.874442 | 0.00335214 | 0.0752987 | 5.64961e-06 | 2(Loss) | true |
