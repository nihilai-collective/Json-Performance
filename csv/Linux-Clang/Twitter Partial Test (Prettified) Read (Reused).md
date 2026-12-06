
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 11123.9 | 0.545763 | 5519.27ms | 631514 | 30 | 2.61927e+06 | 54140.8 | 0.0789923 | 0.222448 | 1(Win) | true |
| Jsonifier | 10957.4 | 0.172871 | 5572.11ms | 631514 | 320 | 2.88898e+06 | 54963.7 | 0.350987 | 0.225818 | 2(Loss) | true |
| simdjson (ondemand) | 8829.77 | 0.200802 | 6843.94ms | 631514 | 160 | 3.0014e+06 | 68207.8 | 0.0260716 | 0.280257 | 3(Loss) | true |
| Glaze | 4104.11 | 0.0838765 | 7726.94ms | 631514 | 640 | 9.69594e+06 | 146745 | 0.0238239 | 0.603149 | 4(Loss) | true |
