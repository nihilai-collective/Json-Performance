
----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4794.76 | 0.107244 | 298.382ms | 14795 | 80 | 796.764 | 2942.71 | 0.00552181 | 0.511495 | 1(Win) | true |
| Glaze | 3568.87 | 0.0677617 | 405.151ms | 14795 | 40 | 287.076 | 3953.53 | 0.00737793 | 0.689049 | 2(Loss) | true |
| simdjson (reflection) | 470.253 | 0.079449 | 3018.71ms | 14795 | 4890 | 2.77878e+06 | 30004.3 | 0.256924 | 5.26011 | 3(Loss) | true |
