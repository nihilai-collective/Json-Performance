
----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4720.83 | 2.27422 | 315.288ms | 14795 | 80 | 369615 | 2988.8 | 0.863931 | 1(Win) | true |
| Glaze | 3523.18 | 1.70445 | 428.763ms | 14795 | 160 | 745500 | 4004.8 | 3.5081 | 2(Loss) | true |
| simdjson (reflection) | 283.818 | 0.488937 | 5023.75ms | 14795 | 640 | 3.78125e+07 | 49713.6 | 1.08993 | 3(Loss) | true |
