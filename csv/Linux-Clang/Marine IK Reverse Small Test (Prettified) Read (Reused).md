
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2775.75 | 0.248089 | 714.823ms | 18245 | 2560 | 619127 | 6268.49 | 0.120435 | 0.887836 | 1(Win) | true |
| Jsonifier | 2544.99 | 0.524824 | 777.399ms | 18245 | 160 | 205999 | 6836.89 | 0.127963 | 0.968955 | 2(Loss) | true |
| simdjson (ondemand) | 1994.36 | 0.103798 | 992.524ms | 18245 | 4890 | 401018 | 8724.5 | 0.366582 | 1.23719 | 3(Loss) | true |
| Glaze | 1840.93 | 0.134537 | 1033.75ms | 18245 | 4890 | 790686 | 9451.63 | 0.302948 | 1.34097 | 4(Loss) | true |
