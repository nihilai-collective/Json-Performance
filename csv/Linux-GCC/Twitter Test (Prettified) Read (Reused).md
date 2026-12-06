
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2806.83 | 0.0622409 | 6189.41ms | 631514 | 640 | 1.14148e+07 | 214569 | 0.127295 | 0.881922 | 1(Win) | true |
| simdjson (reflection) | 2543.84 | 0.093056 | 6798.85ms | 631514 | 1280 | 6.21274e+07 | 236751 | 0.455942 | 0.973114 | 2(Loss) | true |
| Jsonifier (two-stage) | 2523.9 | 0.11614 | 6661.8ms | 631514 | 160 | 1.22887e+07 | 238623 | 0.441706 | 0.980791 | 3(Loss) | true |
| Glaze | 2239.97 | 0.138723 | 7855.22ms | 631514 | 80 | 1.11294e+07 | 268869 | 0.069558 | 1.10514 | 4(Loss) | true |
| simdjson (ondemand) | 1473.84 | 0.177317 | 5444.79ms | 631514 | 80 | 4.20006e+07 | 408631 | 0.408356 | 1.67969 | 5(Loss) | true |
