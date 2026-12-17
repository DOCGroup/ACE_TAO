#ifndef HTTPU_HTTP_PARSE_H
#define HTTPU_HTTP_PARSE_H

#include "HTTPU/http_export.h"

/**
 * Parses an HTTP or FTP URL.
 *
 * The caller distinguishes a missing username from an empty one, and likewise
 * for a password. If the hostname is missing or empty, host() returns null.
 */
class HTTPU_Export HTTP_Parse_URL
{
  // CAVEAT:

  // The user of the class is responsible for testing the difference
  // between a missing username versus an empty one.  Same goes for
  // password The RFC (1738) makes the differentiation for username
  // and password.  If the hostname is missing (or empty), this class
  // always returns a null value for the host.

public:
  HTTP_Parse_URL (char const *url = nullptr);
  ~HTTP_Parse_URL ();
  HTTP_Parse_URL (HTTP_Parse_URL const &) = delete;
  HTTP_Parse_URL (HTTP_Parse_URL &&) = delete;
  HTTP_Parse_URL &operator= (HTTP_Parse_URL const &) = delete;
  HTTP_Parse_URL &operator= (HTTP_Parse_URL &&) = delete;

  void init (char const *url);

  enum URL_SCHEME { HTTP, FTP };

  char const *scheme () const;
  char const *user () const;
  char const *passwd () const;
  char const *host () const;
  int port () const;
  char const *url_path () const;

  enum URL_ERROR { URL_ERROR_NONE, URL_ERROR_STRDUP, URL_ERROR_SCHEME, URL_ERROR_SLASHSLASH };

  int error () const { return( error_ ); }

  int is_cgi () const;

private:
  void parse_url ();
  void parse_scheme (char *&p);
  void parse_host (char *&p);
  void parse_url_path (char *&p);
  void is_cgi (char const *path);

  void set_port_from_scheme ();

private:
  /// Owns the buffer; the remaining string members point into it.
  char *url_;

  char const *scheme_;
  char const *user_;
  char const *passwd_;
  char const *host_;
  int port_;
  char const *url_path_;

  int error_;
  int is_cgi_;
};

#endif /* !defined (HTTPU_HTTP_PARSE_H) */
