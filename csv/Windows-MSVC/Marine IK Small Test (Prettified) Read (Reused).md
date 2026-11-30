
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1995.1 | 0.120144 | 1081.06ms | 18245 | 80 | 8783.23 | 8721.25 | 0.0429799 | 1.23673 | 1(Win) | true |
| Jsonifier | 1689.3 | 0.161253 | 1211.68ms | 18245 | 30 | 8275.86 | 10300 | 0.386847 | 1.46105 | 2(Loss) | true |
| simdjson (ondemand) | 721.072 | 0.161724 | 2609.13ms | 18245 | 2560 | 3.8987e+06 | 24130.4 | 0.270911 | 3.42946 | 3(Loss) | true |
| Glaze | 564.934 | 0.24028 | 3215.94ms | 18245 | 640 | 3.50516e+06 | 30799.7 | 0.635151 | 4.37825 | 4(Loss) | true |
