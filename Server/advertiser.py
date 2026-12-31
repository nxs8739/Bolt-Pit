"""Optional Bolt Pit v0.3.3 heartbeat sender. GPL-3.0-only."""
import http.client
import json
import queue
import threading
import urllib.parse

INTERVAL = 30
TIMEOUT = 5


class Advertiser:
    """Only immutable snapshots cross from the simulation to the HTTP worker."""

    def __init__(self, url, rotation, port):
        target = urllib.parse.urlsplit(url)
        if (target.scheme not in ('http', 'https') or not target.hostname
                or target.username is not None or target.query or target.fragment
                or target.path.rstrip('/') not in ('', '/heartbeat')):
            raise ValueError('expected a master URL such as http://127.0.0.1:2257')
        self.connection = (http.client.HTTPSConnection if target.scheme == 'https'
                           else http.client.HTTPConnection)
        self.host, self.port = target.hostname, target.port
        self.settings = dict(protocol=4, port=port, rotation=tuple(rotation),
                             max_players=8, minutes=10, frag_limit=50)
        self.pending = queue.Queue(maxsize=1)
        self.due = 0.0
        threading.Thread(target=self._run, name='advertiser', daemon=True).start()

    def offer(self, now, map_id, players):
        self.due = now + INTERVAL
        try:
            self.pending.put_nowait((map_id, players))
        except queue.Full:
            pass  # Skip this sample if the HTTP worker is still behind.

    def _post(self, map_id, players):
        body = json.dumps(dict(self.settings, map=map_id, players=players)).encode()
        conn = self.connection(self.host, self.port, timeout=TIMEOUT)
        try:
            conn.request('POST', '/heartbeat', body, {'Content-Type': 'application/json'})
            with conn.getresponse() as reply:
                if not 200 <= reply.status < 300:
                    raise ValueError('HTTP %d' % reply.status)
        finally:
            conn.close()

    def _run(self):
        online = None
        while True:
            snapshot = self.pending.get()
            try:
                self._post(*snapshot)
            except Exception as exc:
                if online is not False:
                    print('Directory unavailable (%s). Retrying on next heartbeat.' % exc, flush=True)
                online = False
            else:
                if not online:
                    print('Directory heartbeat accepted.', flush=True)
                online = True
