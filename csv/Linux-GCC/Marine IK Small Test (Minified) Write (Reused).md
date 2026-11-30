
----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2532.84 | 0.0724597 | 903.835ms | 4918 | 4890 | 8803.68 | 1851.74 | 0.0966165 | 2.07098 | 6.9331 | 1.06995 | 0.000327207 | 0.000102333 | 4.94407e-05 | 1(Win) | true |
| simdjson (reflection) | 1915.7 | 0.165429 | 964.236ms | 4918 | 160 | 2624.62 | 2448.28 | 0.196954 | 2.73372 | 9.57361 | 0.795039 | 0.000568066 | 5.84587e-05 | 2.16043e-05 | 2(Loss) | true |
| Glaze | 1317.84 | 0.0467291 | 1054.93ms | 4604 | 4890 | 11853 | 3331.76 | 0.122246 | 3.94339 | 12.2024 | 0.968289 | 0.000831588 | 6.32952e-05 | 3.01152e-05 | 3(Loss) | true |
