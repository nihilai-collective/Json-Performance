
----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5876.25 | 0.0472077 | 238.123ms | 14795 | 40 | 51.3942 | 2401.12 | 0.132055 | 0.416617 | 1(Win) | true |
| Glaze | 3744.29 | 0.0588066 | 381.523ms | 14795 | 30 | 147.321 | 3768.3 | 0.12488 | 0.656598 | 2(Loss) | true |
| simdjson (reflection) | 496.643 | 0.179363 | 2877.93ms | 14795 | 320 | 830919 | 28410 | 0.264676 | 4.98055 | 3(Loss) | true |
