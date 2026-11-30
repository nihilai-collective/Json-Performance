
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10985.9 | 0.163062 | 5710.83ms | 631514 | 640 | 5.1142e+06 | 54820.8 | 0.259907 | 0.225248 | 1(Win) | true |
| Jsonifier (two-stage) | 10543.8 | 0.267073 | 5766.24ms | 631514 | 320 | 7.44707e+06 | 57119.9 | 0.167851 | 0.234691 | 2(Loss) | true |
| simdjson (ondemand) | 8635.76 | 0.0736492 | 7136.62ms | 631514 | 2560 | 6.75368e+06 | 69740.1 | 0.0620682 | 0.286556 | 3(Loss) | true |
| Glaze | 4108.33 | 0.139892 | 7624.32ms | 631514 | 320 | 1.34576e+07 | 146594 | 0.184561 | 0.602515 | 4(Loss) | true |
