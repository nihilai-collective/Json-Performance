
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5655.68 | 0.419963 | 6007.03ms | 631514 | 30 | 5.99986e+06 | 106487 | 0.430863 | 1(Win) | true |
| Jsonifier (two-stage) | 5549.58 | 0.680971 | 5631.87ms | 631514 | 160 | 8.73821e+07 | 108523 | 0.643073 | 2(Loss) | true |
| simdjson (reflection) | 4921.7 | 0.106154 | 6988.11ms | 631514 | 30 | 506209 | 122368 | 0.388997 | 3(Loss) | true |
| simdjson (ondemand) | 4772.44 | 0.344078 | 7032.56ms | 631514 | 40 | 7.54151e+06 | 126195 | 0.554771 | 4(Loss) | true |
| Glaze | 2888.32 | 0.331162 | 5399.05ms | 631514 | 1280 | 6.10331e+08 | 208515 | 0.617948 | 5(Loss) | true |
