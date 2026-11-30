
----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16688.8 | 0.0849308 | 915.655ms | 31235 | 4890 | 11237.6 | 1784.91 | 0.0506183 | 0.308715 | 1.41169 | 0.234865 | 9.48611e-05 | 1.48358e-05 | 5.51267e-06 | 1(Win) | true |
| Glaze | 5574.31 | 0.152792 | 1268.56ms | 31235 | 1280 | 85331.9 | 5343.81 | 0.350706 | 0.902551 | 3.58447 | 0.627565 | 0.00228345 | 9.52957e-06 | 2.47619e-06 | 2(Loss) | true |
