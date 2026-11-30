
----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8354.85 | 0.111173 | 7248.44ms | 10018896 | 80 | 1.29316e+08 | 1.14362e+06 | 1.27039 | 0.296307 | 1(Win) | true |
| Glaze | 3743.58 | 0.161551 | 8065.71ms | 9930228 | 160 | 2.67228e+09 | 2.52972e+06 | 0.735101 | 0.661333 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 207.753 | 2.64779 | 13103.4ms | 10018896 | 30 | 4.44873e+13 | 4.5991e+07 | 6.32719 | 11.9171 | -(Loss) | false |
