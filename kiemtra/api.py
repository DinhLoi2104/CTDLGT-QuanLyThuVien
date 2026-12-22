"""Chạy sau khi đã biên dịch MaisonWeb.exe. Chỉ dùng thư mục tạm."""
import json, shutil, socket, subprocess, tempfile, time
from pathlib import Path
from contextlib import contextmanager
from urllib.request import Request, urlopen
from urllib.parse import urlencode
from urllib.error import HTTPError

root = Path(__file__).resolve().parents[1]
with socket.socket() as sock:
    sock.bind(("127.0.0.1", 0))
    port = sock.getsockname()[1]
url = f"http://127.0.0.1:{port}/"

@contextmanager
def server(folder):
    process = subprocess.Popen([str(root/"bin"/"MaisonWeb.exe"),str(port)],cwd=folder,
                               stdout=subprocess.DEVNULL)
    try:
        for _ in range(50):
            if process.poll() is not None:
                raise RuntimeError("Máy chủ dừng sớm")
            try:
                with urlopen(url, timeout=2) as response:
                    html = response.read()
                    assert b"Maison Library" in html
                    assert html.count(b'data-page="') == 4
                    assert b'page-dsa' not in html and b'runBenchmark' not in html
                break
            except OSError:
                time.sleep(.1)
        else:
            raise RuntimeError("Không mở được trang chủ")
        yield
    finally:
        process.terminate()
        process.wait(timeout=5)

def api(path, method="GET", status=200, **fields):
    body = urlencode(fields).encode() if fields else None
    req = Request(url+"api/"+path,body,method=method)
    try:
        response = urlopen(req, timeout=20)
    except HTTPError as error:
        response = error
    with response:
        assert response.status == status, (path,response.status)
        return json.load(response)

with tempfile.TemporaryDirectory() as temp:
    folder = Path(temp)
    (folder/"data").mkdir()
    shutil.copytree(root/"web", folder/"web")
    with server(folder):
        assert api("dashboard")["total"] == 0
        for i in range(1,19):
            assert api("book","POST",id=i,title=f"Sách {i}",author="An",year=2020)["ok"]
            api("view","POST",id=i)
        assert not api("book","POST",id=1,title="A",author="B",year=2020)["ok"]
        assert len(api("recent")["items"])==16
        assert api("recent/pop","POST")["id"]==18
        assert api("book?id=17","DELETE")["ok"]
        assert api("recent")["items"][0]["id"]==16
        print("PASS CRUD, duplicate, history limit, pop and delete")
        assert api("book","PUT",id=1,title="Đất",author="An",year=2019)["ok"]
        assert api("books?from=2019&to=2019")["items"][0]["title"]=="Đất"
        assert api("books?page=2")["items"][0]["id"]==11
        assert not api("books?from=2022&to=2020",status=400)["ok"]
        assert not api("book?id=17",status=404)["ok"]
        print("PASS exact lookup, year update, boundaries, pagination")
        assert api("borrow","POST",id=1,card=10)["ok"]
        for card in [20,30,40]:
            assert api("waitlist","POST",id=1,card=card)["ok"]
        assert not api("book?id=1","DELETE")["ok"]
        assert api("waitlist?id=1&card=30","DELETE")["ok"]
        assert api("priority")["items"][0]["waiting"]==[20,40]
        assert not api("return","POST",id=1,card=99)["ok"]
        assert api("return","POST",id=1,card=10)["ok"]
        assert api("dashboard")["popular"][0]["waiting"]==1
        print("PASS FIFO, cancellation, invalid return, top five")
        assert not api("benchmark",status=404)["ok"]
        print("PASS four navigation tabs and retired benchmark endpoint")
        (folder/"data"/"sach.csv.tmp").mkdir()
        assert not api("borrow","POST",500,id=2,card=88)["ok"]
        assert api("book?id=2")["available"]
        print("PASS rollback on failed write")
    with server(folder):
        book=api("book?id=1")
        assert (book["borrower"],book["waiting"],book["loans"])==(20,[40],2)
        assert len(api("dashboard")["recent"])==3
        assert not api("recent")["items"]
        print("PASS restart, CSV history, waiting list and session reset")
