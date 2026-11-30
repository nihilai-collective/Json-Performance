
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1131.73 | 0.166985 | 478.682ms | 4604 | 4890 | 205233 | 3879.64 | 0.188203 | 2.17167 | 1(Win) | true |
| Jsonifier (two-stage) | 939.834 | 0.0934794 | 566.862ms | 4604 | 30 | 572.166 | 4671.8 | 0.212172 | 2.61919 | 2(Loss) | true |
| Glaze | 697.241 | 0.289451 | 714.105ms | 4604 | 2560 | 850540 | 6297.27 | 0.217904 | 3.53417 | 3(Loss) | true |
| simdjson (ondemand) | 556.708 | 0.137512 | 885.861ms | 4604 | 4890 | 575184 | 7886.92 | 0.0520794 | 4.43046 | 4(Loss) | true |
