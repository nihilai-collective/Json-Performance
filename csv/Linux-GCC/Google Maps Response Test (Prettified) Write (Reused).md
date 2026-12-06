
----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 34680.5 | 0.0608175 | 89.0617ms | 31235 | 640 | 174.643 | 858.928 | 0.0994231 | 0.0692132 | 1(Win) | true |
| Glaze | 6277.97 | 0.0432153 | 480.743ms | 31235 | 40 | 168.182 | 4744.85 | 0.098801 | 0.392304 | 2(Loss) | true |
| simdjson (reflection) | 592.607 | 0.220754 | 5223.56ms | 31235 | 320 | 3.94018e+06 | 50266.1 | 0.121358 | 4.17564 | 3(Loss) | true |
